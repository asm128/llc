#include "llc_enum.h"
#include "llc_reader.h"
#include "llc_datatype.h"
#include "llc_math.h"

#ifndef LLC_PARSE_H_23627
#define LLC_PARSE_H_23627

namespace llc
{
	stxp	err_t	parseSign					(vcst_c & strNumber, b8_t & isNegative, b8_t & isFloat)	{
		u2_t				index						= 0;
		if(index < strNumber.size() && strNumber[index] == '+')
			++index;
		if((isNegative = index < strNumber.size() && strNumber[index] == '-'))
			++index;
		if(index < strNumber.size() && strNumber[index] == '+')
			++index;
		if((isFloat = index < strNumber.size() && strNumber[index] == '.'))
			++index;
		rtrn (err_t)index;
	}
	sinx	err_t	parseSign					(vcst_c & strNumber)	{
		u2_t				index						= 0;
		SDataTypeID			typeInfo;		
		if(index < strNumber.size() && strNumber[index] == '+')
			++index;
		if(((typeInfo.IsSigned = index < strNumber.size() && strNumber[index] == '-')))
			++index;
		if(index < strNumber.size() && strNumber[index] == '+')
			++index;
		if(((typeInfo.IsFloat = index < strNumber.size() && strNumber[index] == '.')))
			++index;
		typeInfo.ElementCount = index;
		rtrn (err_t)(DATA_TYPE)typeInfo;
	}

	stxp	vcst_t	DIGITS_HEX					= "0123456789abcdef";
	stxp	vcst_t	DIGITS_DECIMAL				= "0123456789";
	err_t			parseArbitraryBaseInteger	(u2_t base, vcst_t symbolList, vcst_t sourceChars, u3_t * number_);
	tplt<tpnm _tInt>	
	inline	err_t	parseIntegerDecimal			(vcst_t sourceChars, _tInt & number_)	{
		u3_t				number						= 0; 
		err_t				countDigits; 
		if_fail_fe(countDigits = parseArbitraryBaseInteger(10, vcst_t{"0123456789"}, sourceChars, &number)); 
		number_ = (_tInt)number; 
		return countDigits; 
	}

	tplt<tpnm _tDecimal>
	inline	err_t	parseDecimal				(vcst_t sourceChars, _tDecimal & number_) {
		vcst_t			number						= sourceChars;
		b8_t			isNegative					= false, leadingPoint = false;
		err_t			signLength;
		if_fail_fe(signLength = ::llc::parseSign(number, isNegative, leadingPoint));
		if_fail_fe(number.slice(number, signLength));
		u3_t			absolute						= 0;
		err_t			integerDigits;
		if_fail_fe(integerDigits = ::llc::parseIntegerDecimal(number, absolute));
		f3_t			result						= (f3_t)absolute;
		if(leadingPoint) {
			if_true_fef((u2_t)integerDigits != number.size(), "Invalid decimal: '%.*s'.", LLC_VIEW_ARGS(sourceChars));
			result /= ::llc::powui(10, number.size());
		}
		else if((u2_t)integerDigits < number.size()) {
			if_true_fef(number[integerDigits] != '.', "Invalid decimal: '%.*s'.", LLC_VIEW_ARGS(sourceChars));
			vcst_t			fractionText;
			if_fail_fe(number.slice(fractionText, integerDigits + 1));
			u3_t			fraction						= 0;
			err_t			fractionDigits;
			if_fail_fe(fractionDigits = ::llc::parseIntegerDecimal(fractionText, fraction));
			if_true_fef((u2_t)fractionDigits != fractionText.size(), "Invalid decimal: '%.*s'.", LLC_VIEW_ARGS(sourceChars));
			result += fraction / f3_t(::llc::powui(10, fractionDigits));
		}
		number_ = (_tDecimal)(isNegative ? -result : result);
		rtrn sourceChars.size();
	}

	tplt<tpnm _tInt>	
	inline	err_t	parseIntegerHexadecimal		(vcst_t sourceChars, _tInt & number_)	{
		u3_t				number						= 0; 
		err_t countDigits;
		if_fail_fe(countDigits = parseArbitraryBaseInteger(16, vcst_t{"0123456789abcdef"}, sourceChars, &number)); 
		number_ = (_tInt)number; 
		return countDigits; 
	}

	GDEFINE_ENUM_TYPE(STRIP_LITERAL_TYPE, int8_t);
	GDEFINE_ENUM_VALUE(STRIP_LITERAL_TYPE, LITERAL	, 0);
	GDEFINE_ENUM_VALUE(STRIP_LITERAL_TYPE, TOKEN	, 1);
	GDEFINE_ENUM_VALUE(STRIP_LITERAL_TYPE, COUNT	, 2);
	GDEFINE_ENUM_VALUE(STRIP_LITERAL_TYPE, UNKNOWN	, -1);
#pragma pack(push, 1)
    struct SStripLiteralState {
        sc_t					BracketsToSkip		= {};
		bool					InsideToken			= {};
    };
#pragma pack(pop)

    struct SStripLiteralReader : STokenizerBase <STRIP_LITERAL_TYPE> {
        SStripLiteralState		State;
    };

	tydf SToken<STRIP_LITERAL_TYPE> SStripLiteralType;

	err_t				stripLiteralParse				(SStripLiteralReader & stripLiteralReader, apod<SStripLiteralType> & out_types, vcst_t in_format);
	err_t				stripLiteralParseStep			(SStripLiteralReader & stripLiteralReader, apod<SStripLiteralType> & out_types, vcst_t in_format);
	err_t				stripLiteralGetViews			(aobj<vcst_t>		& out_views		, cnst view<cnst SStripLiteralType> & in_resultOfParser, vcst_t in_format);

	err_t				skipToNextCharacter				(u2_t & indexCurrentChar, vcst_c & expression);

} // namespace

#endif // LLC_PARSE_H_23627
