#include "llc_json_expression.h"

#include "llc_expression.h"
#include "llc_parse.h"

usns llc;

llc::err_t			llc::jsonExpressionResolve				(vcst_c & expression, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, vcst_t & output, cnst SExpressionParseOptions & options)								{
    SExpressionReader	reader;
    if_fail_fef(expressionReaderParse(reader, expression, options), "Failed to read JSONeN expression: '%.*s'.", LLC_VIEW_ARGS(expression));
    return jsonExpressionResolve(reader, inputJSON, indexNodeJSON, output, options);
}

llc::err_t			llc::jsonStringPatch
(vcst_c & sourceText, cnst STokenizerBase<JSON_TYPE> & sourceJSON, u2_t indexNodeSource, vcst_c & patchText, cnst STokenizerBase<JSON_TYPE> & patchJSON, u2_t indexNodePatch, asc_t & output, cnst SExpressionParseOptions & options) {
    if_true_fef(indexNodePatch >= patchJSON.Reader.Tree.size(), "Invalid patch root index: %u. Node count: %u.", indexNodePatch, patchJSON.Reader.Tree.size());
    cnst SJSONNode * patchRoot = patchJSON[indexNodePatch];
    if_null_fe(patchRoot);
    if_true_fef(JSON_TYPE_OBJECT != patchRoot->Token->Type, "Invalid patch root type: %s. Expected OBJECT.", get_value_namep(patchRoot->Token->Type));
    if_true_fef(2 != patchRoot->Children.size(), "Patch object requires exactly one expression/value pair. Child count: %u.", patchRoot->Children.size());
    cnst SJSONNode * patchKey = patchRoot->Children[0];
    cnst SJSONNode * patchValue = patchRoot->Children[1];
    if_null_fe(patchKey);
    if_null_fe(patchValue);
    if_true_fef(JSON_TYPE_STRING != patchKey->Token->Type, "Invalid patch key type: %s. Expected STRING.", get_value_namep(patchKey->Token->Type));

    string expression = {};
    if_fail_fe(jsonStringDecode(patchJSON.Reader.View[patchKey->ObjectIndex], expression));
    cnst err_t indexTarget = jsonExpressionResolve(expression, sourceJSON, indexNodeSource, options);
    if_fail_fe(indexTarget);
    cnst SJSONNode * target = sourceJSON[indexTarget];
    if_null_fe(target);

    sliceu2_t targetSpan = target->Token->Span;
    sliceu2_t valueSpan = patchValue->Token->Span;
    if(JSON_TYPE_STRING == target->Token->Type) {
        --targetSpan.Begin;
        ++targetSpan.End;
    }
    if(JSON_TYPE_STRING == patchValue->Token->Type) {
        --valueSpan.Begin;
        ++valueSpan.End;
    }
    if_true_fef(targetSpan.Begin > targetSpan.End || targetSpan.End > sourceText.size(), "Invalid source patch span: %u..%u. Source size: %u.", targetSpan.Begin, targetSpan.End, sourceText.size());
    if_true_fef(valueSpan.Begin > valueSpan.End || valueSpan.End > patchText.size(), "Invalid replacement span: %u..%u. Patch size: %u.", valueSpan.Begin, valueSpan.End, patchText.size());

    vcst_t sourcePrefix = {}, replacement = {}, sourceSuffix = {};
    if_fail_fe(sourceText.slice(sourcePrefix, 0, targetSpan.Begin));
    if_fail_fe(patchText.slice(replacement, valueSpan));
    if_fail_fe(sourceText.slice(sourceSuffix, targetSpan.End));
    if_fail_fe(append_strings(output, sourcePrefix, replacement, sourceSuffix));
    return indexTarget;
}

#define llc_jexpr_info_printf info_printf

llc::err_t			llc::jsonExpressionResolve				(cnst SExpressionReader & reader, cnst STokenizerBase<JSON_TYPE> & inputJSON, u2_t indexNodeJSON, vcst_t & output, cnst SExpressionParseOptions & options){
    SJSONExpressionSolver	results;
    err_t				jsonNodeResultOfEvaluation;
    jsonNodeResultOfEvaluation = jsonExpressionResolve(reader, inputJSON, indexNodeJSON, results, output, options);
    if_true_fef(-1 == jsonNodeResultOfEvaluation, "%s", "Failed to resolve JSON expression.");
    for(u2_t iResult = 0; iResult < results.Results.size(); ++iResult)
        llc_jexpr_info_printf("Result %i: '%.*s' | '%.*s'", iResult, LLC_VIEW_ARGS(results.Results[iResult].Expression), LLC_VIEW_ARGS(results.Results[iResult].Output));
    return jsonNodeResultOfEvaluation;
}


sttc	::llc::err_t	evaluateJSONBool		(cnst ::llc::SJSONNode & jsonToEvaluate, ::llc::vcst_c & boolView, cnst ::llc::SJSONReader & inputJSON)	{
    ::llc::s2_t												evalResult								= -1;
    if(jsonToEvaluate.Token->Type == ::llc::JSON_TYPE_NULL)
        evalResult										= 0;
    else if(jsonToEvaluate.Token->Type == ::llc::JSON_TYPE_BOOLEAN)
        evalResult										= (boolView == ::llc::strBool[1]) ? 1 : 0;
    else if(jsonToEvaluate.Token->Type == ::llc::JSON_TYPE_INTEGER) {
        ::llc::s3_t								value									= {};
        if_fail_fe(::llc::jsonObjectGetInteger(inputJSON, jsonToEvaluate.ObjectIndex, value));
        evalResult										= value == 0 ? 0 : 1;
    }
    else if(jsonToEvaluate.Token->Type == ::llc::JSON_TYPE_DECIMAL) {
        ::llc::f3_t									value									= {};
        if_fail_fe(::llc::jsonObjectGetDecimal(inputJSON, jsonToEvaluate.ObjectIndex, value));
        evalResult										= value == 0 ? 0 : 1;
    }
    else if(jsonToEvaluate.Token->Type == ::llc::JSON_TYPE_STRING)
        evalResult										= boolView.size() ? 1 : 0;
    else if(jsonToEvaluate.Token->Type == ::llc::JSON_TYPE_ARRAY)
        evalResult										= jsonToEvaluate.Children.size() ? 1 : 0;
    else if(jsonToEvaluate.Token->Type == ::llc::JSON_TYPE_OBJECT)
        evalResult										= jsonToEvaluate.Children.size() ? 1 : 0;
    else
        error_printf("Failed to solve expression: %s", ::llc::string(boolView).begin());
    return evalResult;
}

sttc	::llc::err_t	evaluateBoolResult		(cnst ::llc::SJSONNode * jsonToEvaluate, ::llc::s2_t indexNodeJSON, cnst ::llc::vcst_t & boolView, cnst ::llc::SJSONReader & inputJSON)	{
    ::llc::err_t				evalResult								= -1;
    if(indexNodeJSON < 0)
        evalResult										= (0 == boolView.size() || boolView == ::llc::strZero || boolView == ::llc::strBool[0] ||  boolView == ::llc::strNull || boolView == ::llc::strEmptyObj || boolView == ::llc::strEmptyArr) ? 0 : 1;
    else if(indexNodeJSON >= 0)
        evalResult										= ::evaluateJSONBool(*jsonToEvaluate, boolView, inputJSON);
    return evalResult;
}

sttc	::llc::err_t	evaluateAndClearBoolCarry				(::llc::SEvaluationStepResult & lastResult, cnst ::llc::SJSONNode * jsonToEvaluate, ::llc::s2_t indexNodeJSON, cnst ::llc::vcst_t & boolView, cnst ::llc::SJSONReader & inputJSON)	{
    if(false == lastResult.LastValueCarry)
        return ::evaluateBoolResult(jsonToEvaluate, (::llc::s2_t)indexNodeJSON, boolView, inputJSON);
    else {
        lastResult.LastValueCarry						= false;
        return lastResult.LastValue ? 1 : 0;
    }
}

nmsp llc
{
    tydf    SReaderNode <EXPRESSION_READER_TYPE> SExpressionNode;
}
#define LLC_JSON_EXPRESSION_DEBUG

#if defined(LLC_JSON_EXPRESSION_DEBUG)
sttc	llc::err_t	printNode		(cnst ::llc::SExpressionNode * node, ::llc::vcst_c & expressionText)			{
    ::llc::vcst_c		    viewPrintable	= {&expressionText[node->Token->Span.Begin], node->Token->Span.End - node->Token->Span.Begin};
    ::llc::vcst_c		    viewTokenType	= ::llc::get_value_name(node->Token->Type);
    info_printf("Entering expression node type: %u (%s). Node Span: {%u, %u}. Parent index: %u. Object index: %u. Text: %.*s", node->Token->Type, viewTokenType.begin(), node->Token->Span.Begin, node->Token->Span.End, node->Token->ParentIndex, node->ObjectIndex, LLC_VIEW_ARGS(viewPrintable));
    for(::llc::u2_t iChildren = 0; iChildren < node->Children.size(); ++iChildren)
        ::printNode(node->Children[iChildren], expressionText);
    info_printf("Exiting expression node type: %u (%s). Node Span: {%u, %u}. Parent index: %u. Object index: %u. Text: %.*s", node->Token->Type, viewTokenType.begin(), node->Token->Span.Begin, node->Token->Span.End, node->Token->ParentIndex, node->ObjectIndex, LLC_VIEW_ARGS(viewPrintable));
    return 0;
}
#endif

sttc	::llc::err_t	evaluateExpression						(::llc::SJSONExpressionSolver& results, cnst ::llc::SExpressionReader & readerExpression, cnst ::llc::u2_t indexNodeExpression, cnst ::llc::SJSONReader& inputJSON, ::llc::u2_t indexNodeJSON, ::llc::vcst_t & output, cnst ::llc::SExpressionParseOptions & options);

sttc	::llc::err_t	evaluateExpressionAndBoolResult			(::llc::SJSONExpressionSolver& results, cnst ::llc::SExpressionReader & readerExpression, ::llc::u2_t indexExpressionToken, cnst ::llc::SJSONReader & jsonInput, cnst ::llc::s2_t indexJSONNode, cnst ::llc::SExpressionParseOptions & options)	{
    ::llc::vcst_t								viewOfExpressionResult					= {};
    cnst ::llc::s2_t										indexOfResolvedSubExpression			= ::evaluateExpression(results, readerExpression, indexExpressionToken, jsonInput, indexJSONNode, viewOfExpressionResult, options);
    if_true_fef(-1 == indexOfResolvedSubExpression, "Failed to resolve subexpression: '%s'.", ::llc::string(readerExpression.Reader.View[indexExpressionToken]).begin());
    return ::evaluateBoolResult((indexOfResolvedSubExpression >= 0) ? (cnst ::llc::SJSONNode*)jsonInput[indexOfResolvedSubExpression] : 0, indexOfResolvedSubExpression, viewOfExpressionResult, jsonInput);
}

// Returns an index pointing to the resulting JSON element, or a -0xF - the index of the resulting expression element.
sttc	::llc::err_t	evaluateExpression						(::llc::SJSONExpressionSolver& results, cnst ::llc::SExpressionReader & readerExpression, cnst ::llc::u2_t indexNodeExpression, cnst ::llc::SJSONReader& inputJSON, ::llc::u2_t indexNodeJSON, ::llc::vcst_t & output, cnst ::llc::SExpressionParseOptions & options)	{
    if_true_fef(indexNodeExpression >= readerExpression.Reader.Tree.size() || 0 == readerExpression[indexNodeExpression], "Invalid expression node: %u.", indexNodeExpression);
    if_true_fef(indexNodeJSON >= inputJSON.Reader.Tree.size() || 0 == inputJSON[indexNodeJSON], "Invalid input json or index node: %u.", indexNodeJSON);
    cnst ::llc::SExpressionNode	* nodeExpression					= readerExpression[indexNodeExpression];	// Take this
    llc_jexpr_info_printf("Processing expression: '%.*s'", LLC_VIEW_ARGS(readerExpression.Reader.View[indexNodeExpression]));
    ::llc::SEvaluationStepResult	lastResult							= {indexNodeJSON,};
    for(::llc::u2_t iFirstLevelExpression = 0; iFirstLevelExpression < nodeExpression->Children.size(); ++iFirstLevelExpression) {
        cnst ::llc::SExpressionNode		& childToSolve					= *nodeExpression->Children[iFirstLevelExpression];
        cnst ::llc::SJSONNode				* currentJSON					= (0 <= (::llc::s2_t)indexNodeJSON) ? (cnst ::llc::SJSONNode*)inputJSON[indexNodeJSON] : 0;
        //cnst ::llc::SExpressionNode		* currentLiteral				= (0 <= (::llc::s2_t)indexNodeJSON) ? 0 : readerExpression.Tree[(((::llc::s2_t)indexNodeJSON) + 0xF) * -1];
        cnst ::llc::vcst_t					currentView						= lastResult.Output;
        cnst ::llc::vcst_t					currentExpressionView			= readerExpression.Reader.View[childToSolve.ObjectIndex];
        cnst ::llc::JSON_TYPE				currentType						= currentJSON ? currentJSON->Token->Type : ::llc::JSON_TYPE_UNKNOWN;
        cnst ::llc::EXPRESSION_READER_TYPE	expressionType					= childToSolve.Token->Type;
        lastResult.Expression			= currentExpressionView;
        llc_jexpr_info_printf("Reading first-level expression: %u.", iFirstLevelExpression);
        llc_jexpr_info_printf("Current json view  (%u): '%s'", ::llc::string(currentView).begin());
        llc_jexpr_info_printf("Current child view (%u): '%s'", ::llc::string(currentExpressionView).begin());
        if(::llc::EXPRESSION_READER_TYPE_LITERAL == expressionType) {
            lastResult.Output			= output = currentExpressionView;
            lastResult.IndexJSONResult	= -(childToSolve.ObjectIndex + 0xF);
        }
        else {
            if(::llc::EXPRESSION_READER_TYPE_KEY == expressionType) {
                ::llc::vcst_t				strKey							= currentExpressionView;
                if_true_fef(currentJSON && currentType != ::llc::JSON_TYPE_OBJECT, "Only objects can be accessed by key. JSON type: %s. Key to solve: %.*s.", ::llc::get_value_name(currentType).begin(), LLC_VIEW_ARGS(currentExpressionView));
                if(1 == childToSolve.Children.size()
                    && (::llc::EXPRESSION_READER_TYPE_TERM_KEY == childToSolve.Children[0]->Token->Type || ::llc::EXPRESSION_READER_TYPE_TERM_ANY == childToSolve.Children[0]->Token->Type)) {
                    cnst ::llc::err_t indexOfResolvedSubExpression = ::evaluateExpression(results, readerExpression, childToSolve.ObjectIndex, inputJSON, (0 >= lastResult.IndexJSONResult) ? lastResult.IndexJSONResult : lastResult.IndexRootJSONNode, strKey, options);
                    (void)indexOfResolvedSubExpression;
                }
                if_fail_fef(lastResult.IndexJSONResult = ::llc::jsonObjectValueGet(*currentJSON, inputJSON.Reader.View, {strKey.begin(), strKey.size()}), "Key not found: %.*s.", LLC_VIEW_ARGS(strKey));
                lastResult.Output	= output = inputJSON.Reader.View[lastResult.IndexJSONResult];
            }
            else {
                ::llc::vcst_t				viewOfExpressionResult			= {};
                if(::llc::EXPRESSION_READER_TYPE_TERM_INDEX == expressionType) {
                    if_true_fef(currentJSON && currentType != ::llc::JSON_TYPE_ARRAY && currentType != ::llc::JSON_TYPE_STRING, "Only arrays can be accessed by index. JSON type: %s.", ::llc::get_value_name(currentType).begin());
                    cnst ::llc::s2_t			indexOfResolvedSubExpression	= ::evaluateExpression(results, readerExpression, childToSolve.ObjectIndex, inputJSON, lastResult.IndexRootJSONNode, viewOfExpressionResult, options);
                    if_true_fef(-1 == indexOfResolvedSubExpression, "Failed to solve expression: %s.", ::llc::string(currentExpressionView).begin());
                    if_true_fef(indexOfResolvedSubExpression >= 0 && inputJSON.Reader.Token[indexOfResolvedSubExpression].Type != ::llc::JSON_TYPE_INTEGER, "Arrays can only be accessed by index with a json integer. Type found: %s.",::llc::get_value_name(inputJSON.Reader.Token[indexOfResolvedSubExpression].Type).begin());
                    u3_t				numberRead						= 0;
                    if_fail_fe(llc::parseIntegerDecimal(viewOfExpressionResult, numberRead));
                    if(currentType == ::llc::JSON_TYPE_STRING) {
                        if_true_fef(numberRead >= currentView.size(), "String index out of range: %" LLC_FMT_U3 ". String size: %u.", numberRead, currentView.size());
                        lastResult.Output	= output = {&inputJSON.Reader.View[lastResult.IndexJSONResult][(::llc::u2_t)numberRead], 1};
                    }
                    else {
                        if_fail_fef(lastResult.IndexJSONResult = ::llc::jsonArrayValueGet(*currentJSON, (::llc::u2_t)numberRead), "Value not found for index: %lli.", numberRead);
                        lastResult.Output	= output = inputJSON.Reader.View[lastResult.IndexJSONResult];
                    }
                }
                else if(::llc::EXPRESSION_READER_TYPE_TERM_KEY == expressionType) {
                    if_true_fef(currentJSON && currentType != ::llc::JSON_TYPE_OBJECT, "Only objects can be accessed by key. JSON type: %s.", ::llc::get_value_name(currentType).begin());
                    ::llc::s2_t						indexOfResolvedSubExpression			= ::evaluateExpression(results, readerExpression, childToSolve.ObjectIndex, inputJSON, lastResult.IndexRootJSONNode, viewOfExpressionResult, options);
                    if_true_fef(-1 == (lastResult.IndexJSONResult = indexOfResolvedSubExpression), "Failed to solve expression: %s.", ::llc::string(currentExpressionView).begin());
                    ::llc::SExpressionReader	reader;
                    if_fail_fef(llc::expressionReaderParse(reader, viewOfExpressionResult, options), "Failed to read JSONeN expression: '%s'.", ::llc::string(viewOfExpressionResult).begin());
                    indexOfResolvedSubExpression	= ::llc::jsonExpressionResolve(reader, inputJSON, indexNodeJSON, results, output, options);
                    lastResult.Output		= output;
                    if_true_fef(-1 == (lastResult.IndexJSONResult = indexOfResolvedSubExpression), "Failed to evaluate child expression: %.*s.", LLC_VIEW_ARGS(viewOfExpressionResult));
                }
                else if(::llc::EXPRESSION_READER_TYPE_UNARY_NOT == expressionType) {
                    cnst ::llc::s2_t										evalResult							= ::evaluateExpressionAndBoolResult(results, readerExpression, childToSolve.ObjectIndex, inputJSON, lastResult.IndexJSONResult, options);
                    lastResult.SetBoolCarry(0 == evalResult, output);
                    lastResult.Output								= output;
                }
                else if(::llc::EXPRESSION_READER_TYPE_TERM_AND == expressionType) {
                    cnst ::llc::s2_t										prevResult							= ::evaluateAndClearBoolCarry(lastResult, currentJSON, (::llc::s2_t)indexNodeJSON, currentView, inputJSON);
                    ::llc::s2_t												evalResult							= ::evaluateExpressionAndBoolResult(results, readerExpression, childToSolve.ObjectIndex, inputJSON, lastResult.IndexRootJSONNode, options);
                    lastResult.SetBoolCarry(evalResult && prevResult, output);
                    lastResult.Output								= output;
                }
                else if(::llc::EXPRESSION_READER_TYPE_TERM_OR == expressionType) {
                    cnst ::llc::s2_t										prevResult							= ::evaluateAndClearBoolCarry(lastResult, currentJSON, (::llc::s2_t)indexNodeJSON, currentView, inputJSON);
                    cnst ::llc::s2_t										evalResult							= ::evaluateExpressionAndBoolResult(results, readerExpression, childToSolve.ObjectIndex, inputJSON, lastResult.IndexRootJSONNode, options);
                    lastResult.SetBoolCarry(evalResult || prevResult, output);
                    lastResult.Output								= output;
                }
                else if(::llc::EXPRESSION_READER_TYPE_TERM_ANY == expressionType) {
                    cnst ::llc::s2_t										indexOfResolvedSubExpression		= ::evaluateExpression(results, readerExpression, childToSolve.ObjectIndex, inputJSON, lastResult.IndexJSONResult, viewOfExpressionResult, options);
                    lastResult.Output								= output = viewOfExpressionResult;
                    if_true_fef(-1 == indexOfResolvedSubExpression, "Failed to resolve expression: %s.", ::llc::string(currentExpressionView).begin());
                    lastResult.IndexJSONResult									= indexOfResolvedSubExpression;
                }
                else {
                    if(::llc::EXPRESSION_READER_TYPE_TERM_BOOL == expressionType) {
                        cnst ::llc::s2_t										prevResult							= ::evaluateAndClearBoolCarry(lastResult, currentJSON, (::llc::s2_t)indexNodeJSON, currentView, inputJSON);
                        cnst ::llc::s2_t										evalResult							= prevResult ? 0 : 1;
                        {
                            cnst ::llc::u2_t										expressionResultChildIndex			= (iFirstLevelExpression == nodeExpression->Children.size()-1) ? iFirstLevelExpression : iFirstLevelExpression + evalResult;
                            cnst ::llc::SExpressionNode						& childEval							= *nodeExpression->Children[expressionResultChildIndex];
                            cnst ::llc::vcst_t						& childEvalView						= readerExpression.Reader.View[childEval.ObjectIndex];(void)childEvalView;
                            cnst ::llc::s2_t										indexOfResolvedSubExpression		= ::evaluateExpression(results, readerExpression, childEval.ObjectIndex, inputJSON, lastResult.IndexRootJSONNode, viewOfExpressionResult, options);
                            if_true_fef(-1 == indexOfResolvedSubExpression, "Failed to resolve subexpression: '%s'.", ::llc::string(childEvalView).begin());
                            lastResult.Output								= output = viewOfExpressionResult;
                            lastResult.IndexJSONResult						= indexOfResolvedSubExpression;
                        }
                        iFirstLevelExpression							+= prevResult;
                    }
                    else if(::llc::EXPRESSION_READER_TYPE_TERM_EQUALS == expressionType) {
                        cnst ::llc::s2_t										indexOfResolvedSubExpression		= ::evaluateExpression(results, readerExpression, childToSolve.ObjectIndex, inputJSON, lastResult.IndexRootJSONNode, viewOfExpressionResult, options);
                        if_true_fef(-1 == indexOfResolvedSubExpression, "Failed to resolve subexpression: '%s'.", ::llc::string(currentExpressionView).begin());
                        cnst ::llc::JSON_TYPE								resultType							= (indexOfResolvedSubExpression >= 0) ? inputJSON.Reader.Token[indexOfResolvedSubExpression].Type : ::llc::JSON_TYPE_UNKNOWN;
                        cnst ::llc::SJSONNode								* resultJSON						= (indexOfResolvedSubExpression >= 0) ? (cnst ::llc::SJSONNode*)inputJSON[indexOfResolvedSubExpression] : nullptr;
                        if( viewOfExpressionResult == lastResult.Output
                         || (0 == lastResult.Output			.size() && ::llc::strNull		== viewOfExpressionResult	)
                         || (0 == lastResult.Output			.size() && ::llc::strBool[0]	== viewOfExpressionResult	)
                         || (0 == viewOfExpressionResult	.size() && ::llc::strNull		== lastResult.Output		)
                         || (0 == viewOfExpressionResult	.size() && ::llc::strBool[0]	== lastResult.Output		)
                         || (::llc::strBool[0]	== viewOfExpressionResult	&& ::llc::strNull		== lastResult.Output)
                         || (::llc::strNull		== viewOfExpressionResult	&& ::llc::strBool[0]	== lastResult.Output)
                         ) {
                            lastResult.SetBoolCarry(true, output);
                            lastResult.Output								= output;
                        } else {
                            if(currentType == ::llc::JSON_TYPE_STRING || resultType == ::llc::JSON_TYPE_STRING) {
                                lastResult.SetBoolCarry(false, output);
                                lastResult.Output								= output;
                            }
                            else if((currentType == ::llc::JSON_TYPE_INTEGER || currentType == ::llc::JSON_TYPE_DECIMAL)
                                 && (resultType == ::llc::JSON_TYPE_INTEGER || resultType == ::llc::JSON_TYPE_DECIMAL)) {
                                ::llc::f3_t										valueLeft				= 0;
                                ::llc::f3_t										valueRight				= 0;
                                if_fail_fe(::llc::jsonObjectGetDecimal(inputJSON, currentJSON->ObjectIndex, valueLeft));
                                if_fail_fe(::llc::jsonObjectGetDecimal(inputJSON, resultJSON->ObjectIndex, valueRight));
                                lastResult.SetBoolCarry(valueLeft == valueRight, output);
                                lastResult.Output								= output;
                            }
                            else if(::llc::JSON_TYPE_BOOLEAN == resultType	|| ::llc::JSON_TYPE_NULL == resultType
                                 || ::llc::JSON_TYPE_BOOLEAN == currentType	|| ::llc::JSON_TYPE_NULL == currentType	) {
                                cnst ::llc::s2_t										prevResult							= ::evaluateAndClearBoolCarry	(lastResult, currentJSON, (::llc::s2_t)indexNodeJSON, currentView, inputJSON);
                                cnst ::llc::s2_t										evalResult							= ::evaluateBoolResult			(resultJSON, indexOfResolvedSubExpression, viewOfExpressionResult, inputJSON);;
                                lastResult.SetBoolCarry(evalResult == prevResult, output);
                                lastResult.Output								= output;
                            }
                            else if(currentJSON) {
                                if((indexOfResolvedSubExpression >= 0) && currentType != resultType) {
                                    lastResult.SetBoolCarry(false, output);
                                    lastResult.Output								= output;
                                }
                                else if(currentType == ::llc::JSON_TYPE_ARRAY	) { if(indexOfResolvedSubExpression < 0) { lastResult.SetBoolCarry(lastResult.Output == viewOfExpressionResult, output); lastResult.Output = output; } else { lastResult.SetBoolCarry(::llc::jsonCompareArray	(*currentJSON, *resultJSON, inputJSON.Reader.View), output); lastResult.Output = output; }  }
                                else if(currentType == ::llc::JSON_TYPE_OBJECT	) { if(indexOfResolvedSubExpression < 0) { lastResult.SetBoolCarry(lastResult.Output == viewOfExpressionResult, output); lastResult.Output = output; } else { lastResult.SetBoolCarry(::llc::jsonCompareObject	(*currentJSON, *resultJSON, inputJSON.Reader.View), output); lastResult.Output = output; }  }
                            }
                            else {
                                if(indexOfResolvedSubExpression < 0) {
                                    lastResult.SetBoolCarry(lastResult.Output == viewOfExpressionResult, output);
                                    lastResult.Output								= output;
                                }
                                else if(resultType == ::llc::JSON_TYPE_ARRAY	) { lastResult.SetBoolCarry(lastResult.Output == viewOfExpressionResult, output); lastResult.Output = output; }
                                else if(resultType == ::llc::JSON_TYPE_OBJECT	) { lastResult.SetBoolCarry(lastResult.Output == viewOfExpressionResult, output); lastResult.Output = output; }
                            }
                        }
                    }
                    else {
                        error_printf("Unrecognized expression reader type: '%s'.", ::llc::get_value_name(childToSolve.Token->Type).begin());
                        return -1;
                    }
                }
            }
        }
        if_fail_fe(results.Results.push_back(lastResult));
        indexNodeJSON									= lastResult.IndexJSONResult;
    }
    return lastResult.IndexJSONResult;
}
llc::err_t		llc::jsonExpressionResolve	(cnst SExpressionReader & reader, cnst STokenizerBase<JSON_TYPE>& inputJSON, u2_t indexNodeJSON, SJSONExpressionSolver & results, vcst_t & output, cnst SExpressionParseOptions & options) {
    if_fail_fe(reader.Reader.Token.enumerate([&reader](u2_t iView, cnst SToken<EXPRESSION_READER_TYPE> & token) {
        vcst_c              expressionView              = reader.Reader.View[iView];
        if(expressionView.size()) {
            llc_jexpr_info_printf("Expression element: %.*s. Token type: %s. Parent: %i. Begin: %u. End: %u.", LLC_VIEW_ARGS(expressionView), get_value_namep(token.Type), token.ParentIndex, token.Span.Begin, token.Span.End);
        }
        rtn0;
    }));
    vcst_t					evaluated								= {};
    SJSONExpressionSolver	pendingResults							= {};
    s2_t					jsonNodeResultOfEvaluation				= -1;
    if(reader.Reader.Tree.size()) {
#if defined(LLC_JSON_EXPRESSION_DEBUG)
        ::printNode(reader[0], reader.Reader.View[0]);
#endif
        jsonNodeResultOfEvaluation	= ::evaluateExpression(pendingResults, reader, 0, inputJSON, indexNodeJSON, evaluated, options);
        if_true_fef(-1 == jsonNodeResultOfEvaluation, "Failed to evaluate expression: %.*s.", LLC_VIEW_ARGS(reader.Reader.View[0]));
    }
    if(evaluated.size()) {
        llc_jexpr_info_printf("Result of expression evaluation: %.*s.", LLC_VIEW_ARGS(evaluated));
    }
    if_fail_fe(results.Results.reserve(results.Results.size() + pendingResults.Results.size()));
    for(u2_t iResult = 0; iResult < pendingResults.Results.size(); ++iResult)
        if_fail_fe(results.Results.push_back(pendingResults.Results[iResult]));
    output												= evaluated;
    return jsonNodeResultOfEvaluation;
}
