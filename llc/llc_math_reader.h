#include "llc_parse.h"
#include "llc_math.h"

#ifndef LLC_MATH_READER_H_261205
#define LLC_MATH_READER_H_261205

nmsp llc
{
	GDEFINE_ENUM_TYPE (MATH_READER_TYPE, s0_t);
	GDEFINE_ENUM_VALUE(MATH_READER_TYPE, LEVEL  , 0);
	GDEFINE_ENUM_VALUE(MATH_READER_TYPE, PAIR   , 1);
	GDEFINE_ENUM_VALUE(MATH_READER_TYPE, LHR    , 2);
	GDEFINE_ENUM_VALUE(MATH_READER_TYPE, RHR    , 3);
	GDEFINE_ENUM_VALUE(MATH_READER_TYPE, TERM   , 4);
	GDEFINE_ENUM_VALUE(MATH_READER_TYPE, UNKNOWN, -1);

	stct SMathReaderResult {
		f3_t	LHR		= {};
		f3_t	RHR		= {};
		b8_t	Pair	= false;
		b8_t	Equal	= false;
	};

	stin err_t mathReaderRulesSet(SReader<MATH_READER_TYPE> & reader) {
		stxp SReaderCommand<MATH_READER_TYPE> openLevel[] =
			{{READER_COMMAND_OPEN_LEVEL, MATH_READER_TYPE_LEVEL, true}, {READER_COMMAND_OPEN_TERM, MATH_READER_TYPE_TERM, false}};
		stxp SReaderCommand<MATH_READER_TYPE> closeLevel[] =
			{{READER_COMMAND_CLOSE_TERM, MATH_READER_TYPE_TERM, false}, {READER_COMMAND_CLOSE_LEVEL, MATH_READER_TYPE_LEVEL, true}};
		stxp SReaderCommand<MATH_READER_TYPE> openPair[] =
			{{READER_COMMAND_OPEN_PAIR, MATH_READER_TYPE_PAIR, true}};
		stxp SReaderCommand<MATH_READER_TYPE> nextTerm[] =
			{{READER_COMMAND_CLOSE_TERM, MATH_READER_TYPE_TERM, false}, {READER_COMMAND_OPEN_TERM, MATH_READER_TYPE_TERM, false}};
		stxp SReaderCommand<MATH_READER_TYPE> closeTerm[] =
			{{READER_COMMAND_CLOSE_TERM, MATH_READER_TYPE_TERM, false}};
		stxp SReaderRule<MATH_READER_TYPE> rules[] =
			{ {{MATH_READER_TYPE_TERM }, "(" , openLevel }
			, {{MATH_READER_TYPE_TERM }, ")" , closeLevel}
			, {{MATH_READER_TYPE_TERM }, "=" , openPair  }
			, {{MATH_READER_TYPE_TERM }, "+" , nextTerm  }
			, {{MATH_READER_TYPE_TERM }, "-" , nextTerm  }
			, {{MATH_READER_TYPE_TERM }, "*" , nextTerm  }
			, {{MATH_READER_TYPE_TERM }, "/" , nextTerm  }
			, {{MATH_READER_TYPE_TERM }, "^" , nextTerm  }
			, {{MATH_READER_TYPE_TERM }, "," , nextTerm  }
			, {{MATH_READER_TYPE_TERM, MATH_READER_TYPE_LEVEL, true}, {}, closeTerm}
			, {{MATH_READER_TYPE_TERM, MATH_READER_TYPE_LHR  , true}, {}, closeTerm}
			, {{MATH_READER_TYPE_TERM, MATH_READER_TYPE_RHR  , true}, {}, closeTerm}
			};
		rtrn readerRulesSet<MATH_READER_TYPE>(reader, rules);
	}

	stct SMathReaderState {
		SReader<MATH_READER_TYPE>	* Reader	= {};
		vcst_t	Source	= {};
		u2_t	Index	= {};
	};

	stin b8_t mathReaderIsDigit(sc_t character) { rtrn character >= '0' && character <= '9'; }
	stin b8_t mathReaderIsName(sc_t character) { rtrn (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') || character == '_' || mathReaderIsDigit(character); }
	stin b8_t mathReaderIsSpace(sc_t character) { rtrn character == ' ' || character == '\t' || character == '\r' || character == '\n'; }
	stin b8_t mathReaderStartsWith(vcst_t text, vcst_t prefix) { rtrn text.size() >= prefix.size() && vcst_t{text.begin(), prefix.size()} == prefix; }

	stin err_t mathReaderSkipSpace(SMathReaderState & state) {
		cnst err_t next = state.Source.find([](sc_c & character) { rtrn false == mathReaderIsSpace(character); }, state.Index);
		state.Index = ::llc::failed(next) ? state.Source.size() : (u2_t)next;
		rtrn state.Index;
	}

	stin b8_t mathReaderConsume(SMathReaderState & state, sc_t symbol) {
		mathReaderSkipSpace(state);
		if(state.Index >= state.Source.size() || state.Source[state.Index] != symbol)
			rtrn false;
		++state.Index;
		rtrn true;
	}

	stin err_t mathReaderPairPush(SMathReaderState & state, s2_t left, s2_t right, vcst_t symbol, s2_t & output) {
		if_null_fe(state.Reader);
		rtrn readerPairPush(*state.Reader, left, right, MATH_READER_TYPE_PAIR, MATH_READER_TYPE_LHR, MATH_READER_TYPE_RHR, symbol, state.Source, output);
	}

	stin err_t mathReaderReadAdditive(SMathReaderState & state, f3_t & value, s2_t & token);

	stin err_t mathReaderReadNumber(SMathReaderState & state, f3_t & value, s2_t & token) {
		mathReaderSkipSpace(state);
		cnst u2_t begin = state.Index;
		b8_t point = false;
		cnst err_t endFound = state.Source.find([&point](sc_c & character) {
			if(mathReaderIsDigit(character))
				rtrn false;
			if(character == '.' && false == point) {
				point = true;
				rtrn false;
			}
			rtrn true;
		}, begin);
		cnst u2_t end = ::llc::failed(endFound) ? state.Source.size() : (u2_t)endFound;
		if_true_fef(end == begin || (end == begin + 1 && state.Source[begin] == '.'), "Expected a number at offset %u.", begin);
		vcst_t text;
		if_fail_fe(state.Source.slice(text, begin, end - begin));
		if_fail_fe(::llc::parseDecimal(text, value));
		state.Index = end;
		if_null_fe(state.Reader);
		if_fail_fe(readerTokenPush(*state.Reader, -1, MATH_READER_TYPE_TERM, false, {begin, end}, state.Source, token));
		rtrn end - begin;
	}

	stin err_t mathReaderReadName(SMathReaderState & state, vcst_t & name) {
		mathReaderSkipSpace(state);
		cnst u2_t begin = state.Index;
		cnst err_t endFound = state.Source.find([](sc_c & character) { rtrn false == mathReaderIsName(character); }, begin);
		cnst u2_t end = ::llc::failed(endFound) ? state.Source.size() : (u2_t)endFound;
		if_true_fef(end == begin, "Expected a name at offset %u.", begin);
		if_fail_fe(state.Source.slice(name, begin, end - begin));
		state.Index = end;
		rtrn end - begin;
	}

	stin err_t mathReaderRoot(f3_t index, f3_t radicand, f3_t & value) {
		if_true_fef(0 == index, "%s", "A root index cannot be zero.");
		if(radicand < 0) {
			cnst f3_t integerIndex = ::floor(index);
			if_true_fef(integerIndex != index || 0 == ((s3_t)integerIndex & 1), "Even or fractional root of a negative value: root(%.17g, %.17g).", index, radicand);
			value = -::pow(-radicand, 1.0 / index);
		}
		else
			value = ::pow(radicand, 1.0 / index);
		if_zero_fef(::isfinite(value), "Non-finite root result: root(%.17g, %.17g).", index, radicand);
		rtrn 0;
	}

	stin err_t mathReaderLog(f3_t base, f3_t argument, f3_t & value) {
		if_true_fef(base <= 0 || base == 1 || argument <= 0, "Invalid logarithm: log(%.17g, %.17g).", base, argument);
		value = ::log(argument) / ::log(base);
		if_zero_fef(::isfinite(value), "Non-finite logarithm result: log(%.17g, %.17g).", base, argument);
		rtrn 0;
	}

	stin err_t mathReaderFunction(vcst_t name, f3_t first, b8_t hasSecond, f3_t second, f3_t & value) {
		if(name == "sqrt") {
			if_true_fef(hasSecond || first < 0, "Invalid sqrt arguments: %.17g.", first);
			value = ::sqrt(first);
		}
		else if(name == "root") {
			if_zero_fef(hasSecond, "%s", "root(index, value) requires two arguments.");
			if_fail_fe(mathReaderRoot(first, second, value));
		}
		else if(name == "log") {
			if(hasSecond) {
				if_fail_fe(mathReaderLog(first, second, value));
			}
			else {
				if_fail_fe(mathReaderLog(10, first, value));
			}
		}
		else if(name == "log10") {
			if_true_fef(hasSecond, "%s", "log10(value) takes one argument.");
			if_fail_fe(mathReaderLog(10, first, value));
		}
		else if(name == "ln") {
			if_true_fef(hasSecond || first <= 0, "Invalid ln arguments: %.17g.", first);
			value = ::log(first);
		}
		else if(name == "exp") {
			if_true_fef(hasSecond, "%s", "exp(value) takes one argument.");
			value = ::exp(first);
		}
		else if(name == "pow") {
			if_zero_fef(hasSecond, "%s", "pow(base, exponent) requires two arguments.");
			value = ::pow(first, second);
		}
		else if(name == "sin") {
			if_true_fef(hasSecond, "%s", "sin(value) takes one argument.");
			value = ::sin(first);
		}
		else if(name == "cos") {
			if_true_fef(hasSecond, "%s", "cos(value) takes one argument.");
			value = ::cos(first);
		}
		else if(name == "tan") {
			if_true_fef(hasSecond, "%s", "tan(value) takes one argument.");
			value = ::tan(first);
		}
		else if(name == "asin") {
			if_true_fef(hasSecond || first < -1 || first > 1, "Invalid asin arguments: %.17g.", first);
			value = ::asin(first);
		}
		else if(name == "acos") {
			if_true_fef(hasSecond || first < -1 || first > 1, "Invalid acos arguments: %.17g.", first);
			value = ::acos(first);
		}
		else if(name == "atan") {
			if_true_fef(hasSecond, "%s", "atan(value) takes one argument.");
			value = ::atan(first);
		}
		else if(name == "abs") {
			if_true_fef(hasSecond, "%s", "abs(value) takes one argument.");
			value = ::fabs(first);
		}
		else
			rtrn -1;
		if_zero_fef(::isfinite(value), "Non-finite result from '%.*s'.", LLC_VIEW_ARGS(name));
		rtrn 0;
	}

	stin err_t mathReaderReadPrimary(SMathReaderState & state, f3_t & value, s2_t & token) {
		mathReaderSkipSpace(state);
		if_true_fef(state.Index >= state.Source.size(), "%s", "Expected a value at end of expression.");
		cnst u2_t begin = state.Index;
		if(mathReaderConsume(state, '(')) {
			s2_t child;
			if_fail_fe(mathReaderReadAdditive(state, value, child));
			if_zero_fef(mathReaderConsume(state, ')'), "Expected ')' at offset %u.", state.Index);
			if_null_fe(state.Reader);
			rtrn readerLevelPush(*state.Reader, child, MATH_READER_TYPE_LEVEL, {begin, state.Index}, state.Source, token);
		}
		cnst sc_t firstCharacter = state.Source[state.Index];
		if(mathReaderIsDigit(firstCharacter) || firstCharacter == '.')
			rtrn mathReaderReadNumber(state, value, token);
		if_true_fef(false == mathReaderIsName(firstCharacter) || mathReaderIsDigit(firstCharacter), "Unexpected symbol '%c' at offset %u.", firstCharacter, state.Index);
		vcst_t name;
		if_fail_fe(mathReaderReadName(state, name));
		cnst u2_t nameEnd = state.Index;
		if(name == "pi" || name == "e") {
			value = name == "pi" ? ::llc::math_pi : 2.7182818284590452353602874713527;
			if_null_fe(state.Reader);
			rtrn readerTokenPush(*state.Reader, -1, MATH_READER_TYPE_TERM, false, {begin, nameEnd}, state.Source, token);
		}

		cnst vcst_t symbol = name;
		f3_t fixedBase = {};
		b8_t hasFixedBase = false;
		if(name.size() > 4 && mathReaderStartsWith(name, "log_")) {
			vcst_t baseText;
			if_fail_fe(name.slice(baseText, 4));
			if_fail_fe(::llc::parseDecimal(baseText, fixedBase));
			name = "log";
			hasFixedBase = true;
		}
		else if(name.size() > 5 && mathReaderStartsWith(name, "root_")) {
			vcst_t baseText;
			if_fail_fe(name.slice(baseText, 5));
			if_fail_fe(::llc::parseDecimal(baseText, fixedBase));
			name = "root";
			hasFixedBase = true;
		}
		mathReaderSkipSpace(state);
		cnst u2_t levelBegin = state.Index;
		if_zero_fef(mathReaderConsume(state, '('), "Expected '(' after '%.*s'.", LLC_VIEW_ARGS(name));
		f3_t first;
		s2_t firstToken;
		if_fail_fe(mathReaderReadAdditive(state, first, firstToken));
		f3_t second = {};
		mathReaderSkipSpace(state);
		cnst u2_t commaOffset = state.Index;
		cnst b8_t hasSecond = mathReaderConsume(state, ',');
		s2_t secondToken = -1;
		if(hasSecond) {
			if_fail_fe(mathReaderReadAdditive(state, second, secondToken));
		}
		if_zero_fef(mathReaderConsume(state, ')'), "Expected ')' after '%.*s' arguments.", LLC_VIEW_ARGS(name));
		s2_t argumentsToken = firstToken;
		if(hasSecond) {
			vcst_t comma;
			if_fail_fe(state.Source.slice(comma, commaOffset, 1));
			if_fail_fe(mathReaderPairPush(state, firstToken, secondToken, comma, argumentsToken));
		}
		if_null_fe(state.Reader);
		s2_t argumentLevel;
		if_fail_fe(readerLevelPush(*state.Reader, argumentsToken, MATH_READER_TYPE_LEVEL, {levelBegin, state.Index}, state.Source, argumentLevel));
		s2_t functionToken;
		if_fail_fe(readerTokenPush(*state.Reader, -1, MATH_READER_TYPE_TERM, false, {begin, nameEnd}, state.Source, functionToken));
		if_fail_fe(mathReaderPairPush(state, functionToken, argumentLevel, symbol, token));
		state.Reader->Token[token].Span = {begin, state.Index};
		if(hasFixedBase) {
			if_true_fef(hasSecond, "'%.*s_' form takes one argument.", LLC_VIEW_ARGS(name));
			rtrn name == "log" ? mathReaderLog(fixedBase, first, value) : mathReaderRoot(fixedBase, first, value);
		}
		rtrn mathReaderFunction(name, first, hasSecond, second, value);
	}

	stin err_t mathReaderReadPower(SMathReaderState & state, f3_t & value, s2_t & token);

	stin err_t mathReaderReadUnary(SMathReaderState & state, f3_t & value, s2_t & token) {
		mathReaderSkipSpace(state);
		cnst u2_t symbolOffset = state.Index;
		cnst b8_t positive = mathReaderConsume(state, '+');
		cnst b8_t negative = false == positive && mathReaderConsume(state, '-');
		if(positive || negative) {
			s2_t operand;
			if_fail_fe(mathReaderReadUnary(state, value, operand));
			if(negative)
				value = -value;
			if_null_fe(state.Reader);
			s2_t operation;
			if_fail_fe(readerTokenPush(*state.Reader, -1, MATH_READER_TYPE_TERM, false, {symbolOffset, symbolOffset + 1}, state.Source, operation));
			vcst_t symbol;
			if_fail_fe(state.Source.slice(symbol, symbolOffset, 1));
			if_fail_fe(mathReaderPairPush(state, operation, operand, symbol, token));
			rtrn 0;
		}
		rtrn mathReaderReadPower(state, value, token);
	}

	stin err_t mathReaderReadPower(SMathReaderState & state, f3_t & value, s2_t & token) {
		if_fail_fe(mathReaderReadPrimary(state, value, token));
		mathReaderSkipSpace(state);
		cnst u2_t symbolOffset = state.Index;
		if(mathReaderConsume(state, '^')) {
			f3_t exponent;
			s2_t right;
			if_fail_fe(mathReaderReadUnary(state, exponent, right));
			value = ::pow(value, exponent);
			if_zero_fef(::isfinite(value), "Non-finite power result at offset %u.", state.Index);
			vcst_t symbol;
			if_fail_fe(state.Source.slice(symbol, symbolOffset, 1));
			s2_t pair;
			if_fail_fe(mathReaderPairPush(state, token, right, symbol, pair));
			token = pair;
		}
		rtrn 0;
	}

	stin b8_t mathReaderStartsPrimary(cnst SMathReaderState & state) {
		if(state.Index >= state.Source.size())
			rtrn false;
		cnst sc_t symbol = state.Source[state.Index];
		rtrn symbol == '(' || symbol == '.' || mathReaderIsDigit(symbol) || ((symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z') || symbol == '_');
	}

	stin err_t mathReaderReadMultiplicativeTail(SMathReaderState & state, f3_t accumulated, s2_t accumulatedToken, f3_t & value, s2_t & token) {
		mathReaderSkipSpace(state);
		cnst u2_t symbolOffset = state.Index;
		cnst b8_t multiply = mathReaderConsume(state, '*');
		cnst b8_t divide = false == multiply && mathReaderConsume(state, '/');
		cnst b8_t implicitMultiply = false == multiply && false == divide && mathReaderStartsPrimary(state);
		if(false == multiply && false == divide && false == implicitMultiply) {
			value = accumulated;
			token = accumulatedToken;
			rtrn 0;
		}
		f3_t right;
		s2_t rightToken;
		if_fail_fe(mathReaderReadUnary(state, right, rightToken));
		if_true_fef(divide && 0 == right, "%s", "Division by zero.");
		vcst_t symbol = "*";
		if(false == implicitMultiply)
			if_fail_fe(state.Source.slice(symbol, symbolOffset, 1));
		s2_t pair;
		if_fail_fe(mathReaderPairPush(state, accumulatedToken, rightToken, symbol, pair));
		rtrn mathReaderReadMultiplicativeTail(state, divide ? accumulated / right : accumulated * right, pair, value, token);
	}

	stin err_t mathReaderReadMultiplicative(SMathReaderState & state, f3_t & value, s2_t & token) {
		f3_t left;
		s2_t leftToken;
		if_fail_fe(mathReaderReadUnary(state, left, leftToken));
		rtrn mathReaderReadMultiplicativeTail(state, left, leftToken, value, token);
	}

	stin err_t mathReaderReadAdditiveTail(SMathReaderState & state, f3_t accumulated, s2_t accumulatedToken, f3_t & value, s2_t & token) {
		mathReaderSkipSpace(state);
		cnst u2_t symbolOffset = state.Index;
		cnst b8_t add = mathReaderConsume(state, '+');
		cnst b8_t subtract = false == add && mathReaderConsume(state, '-');
		if(false == add && false == subtract) {
			value = accumulated;
			token = accumulatedToken;
			rtrn 0;
		}
		f3_t right;
		s2_t rightToken;
		if_fail_fe(mathReaderReadMultiplicative(state, right, rightToken));
		vcst_t symbol;
		if_fail_fe(state.Source.slice(symbol, symbolOffset, 1));
		s2_t pair;
		if_fail_fe(mathReaderPairPush(state, accumulatedToken, rightToken, symbol, pair));
		rtrn mathReaderReadAdditiveTail(state, add ? accumulated + right : accumulated - right, pair, value, token);
	}

	stin err_t mathReaderReadAdditive(SMathReaderState & state, f3_t & value, s2_t & token) {
		f3_t left;
		s2_t leftToken;
		if_fail_fe(mathReaderReadMultiplicative(state, left, leftToken));
		rtrn mathReaderReadAdditiveTail(state, left, leftToken, value, token);
	}

	stin err_t mathReaderEvaluate(SReader<MATH_READER_TYPE> & reader, vcst_t expression, SMathReaderResult & result) {
		if_zero_fef(reader.Rule.size(), "%s", "Math reader rules are not installed.");
		if_fail_fe(reader.Reset());
		if_fail_fe(reader.View.clear());
		if_fail_fe(reader.Tree.clear());
		if_fail_fe(reader.TreeMap.clear());
		SMathReaderState state = {&reader, expression};
		SMathReaderResult evaluated;
		s2_t resultToken;
		if_fail_fe(mathReaderReadAdditive(state, evaluated.LHR, resultToken));
		mathReaderSkipSpace(state);
		if(state.Index < expression.size() && expression[state.Index] == '=') {
			cnst u2_t pairOffset = state.Index++;
			evaluated.Pair = true;
			s2_t rightToken;
			if_fail_fe(mathReaderReadAdditive(state, evaluated.RHR, rightToken));
			cnst f3_t scale = ::llc::max(1.0, ::llc::max(::fabs(evaluated.LHR), ::fabs(evaluated.RHR)));
			evaluated.Equal = ::fabs(evaluated.LHR - evaluated.RHR) <= ::llc::math_epsilon * scale;
			vcst_t symbol;
			if_fail_fe(expression.slice(symbol, pairOffset, 1));
			s2_t pairToken;
			if_fail_fe(mathReaderPairPush(state, resultToken, rightToken, symbol, pairToken));
			resultToken = pairToken;
		}
		mathReaderSkipSpace(state);
		if_true_fef(state.Index != expression.size(), "Unexpected symbol '%c' at offset %u.", expression[state.Index], state.Index);
		s2_t rootToken;
		if_fail_fe(readerLevelPush(reader, resultToken, MATH_READER_TYPE_LEVEL, {0, expression.size()}, expression, rootToken));
		reader.Token[rootToken].ParentIndex = -1;
		reader.State.IndexCurrentChar = expression.size();
		reader.State.IndexCurrentElement = -1;
		reader.State.CurrentElement = 0;
		reader.State.NestLevel = 0;
		reader.State.Flags.DoneReading = true;
		result = evaluated;
		rtrn 0;
	}

	stin err_t mathReaderEvaluate(vcst_t expression, SMathReaderResult & result) {
		SReader<MATH_READER_TYPE> reader;
		if_fail_fe(mathReaderRulesSet(reader));
		rtrn mathReaderEvaluate(reader, expression, result);
	}
} // nmsp

#endif // LLC_MATH_READER_H_261205
