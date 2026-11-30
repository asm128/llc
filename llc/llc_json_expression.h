#include "llc_json.h"
#include "llc_expression.h"

#ifndef LLC_JSON_EXPRESSION_9238749283744
#define LLC_JSON_EXPRESSION_9238749283744

namespace llc
{
	stxp	vcst_c			strEmptyObj				= "{}";
	stxp	vcst_c			strEmptyArr				= "[]";
	stxp	vcst_c			strNull					= "null";
	stxp	vcst_c			strBool		[2]			= {"false", "true"};
	stxp	vcst_c			strZero					= "0";
	struct SEvaluationStepResult {
		u2_t					IndexRootJSONNode		;
		s2_t					IndexJSONResult			;
		u3_t					LastValue				;
		vcst_t					Output					;
		vcst_t					Expression				;
		b8_t					LastValueCarry			;

		err_t					SetBoolCarry			(b8_t evalResult, vcst_t & output)	{
			IndexJSONResult			= -5;
			LastValueCarry			= true	;
			LastValue				= evalResult ? 1 : 0;
			output					= strBool[LastValue];
			return 0;
		}
	};

	struct SJSONExpressionSolver {
		aobj<SEvaluationStepResult>	Results;
	};

			err_t		jsonExpressionResolve		(cnst SExpressionReader & reader, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, SJSONExpressionSolver & results, vcst_t & output, cnst SExpressionParseOptions & options = EXPRESSION_PARSE_LLC);
			err_t		jsonExpressionResolve		(cnst SExpressionReader & reader, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, vcst_t & output, cnst SExpressionParseOptions & options = EXPRESSION_PARSE_LLC);
	stin	err_t		jsonExpressionResolve		(cnst SExpressionReader & reader, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, cnst SExpressionParseOptions & options = EXPRESSION_PARSE_LLC)	{ vcst_t dead; return jsonExpressionResolve(reader, inputJSON, indexNodeJSON, dead, options); }

			err_t		jsonExpressionResolve		(vcst_c & expressionText, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, vcst_t & output, cnst SExpressionParseOptions & options = EXPRESSION_PARSE_LLC);
	stin	err_t		jsonExpressionResolve		(vcst_c & expressionText, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, cnst SExpressionParseOptions & options = EXPRESSION_PARSE_LLC) { vcst_t dead; return jsonExpressionResolve(expressionText, inputJSON, indexNodeJSON, dead, options); }
			err_t		jsonStringPatch			(vcst_c & sourceText, cnst STokenizerBase<JSON_TYPE> & sourceJSON, u2_t indexNodeSource, vcst_c & patchText, cnst STokenizerBase<JSON_TYPE> & patchJSON, u2_t indexNodePatch, asc_t & output, cnst SExpressionParseOptions & options = EXPRESSION_PARSE_LLC);
	stin	err_t		jsonStringFormat			(vcst_c & formatText, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, asc_t & output, cnst SExpressionParseOptions & options = EXPRESSION_PARSE_LLC)					{
		rtrn expressionStringFormat(formatText, [&options, inputJSON, indexNodeJSON](vcst_c & expression, vcst_t & resolved) {
			rtrn jsonExpressionResolve(expression, inputJSON, indexNodeJSON, resolved, options);
		}, output);
	}
} // namespace

#endif // LLC_JSON_EXPRESSION_9238749283744
