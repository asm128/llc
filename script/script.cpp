#include "llc_runtime.h"
#include "llc_file.h"
#include "llc_json.h"
#include "llc_json_expression.h"

stxp ::llc::vcst_c input_json = R"jenjson(
[
        { "properties" : [{ "name" : "color", "type" : "string"}, { "name" : "age", "type" : "int"} ]
        , "selection"  : {"index" : 1 , "active" : true }
        , "people"     :
                [{ "name"     : "David"
                 , "property" :
                        { "color" : "red", "age" : 25 }
                },
                { "name"      : "Charles"
                 , "property" :
                        { "color" : "green", "age" : 32 }
                },
                { "name"      : "Charles"
                 , "property" :
                        { "color" : "blue", "age" : 95 }
                },
                ],
        },
]
)jenjson";
stxp ::llc::vcst_c input_patch = R"jenpatch({"['0'].people['1'].property.age":33})jenpatch";

sttc ::llc::err_t script_main(::llc::SRuntimeValues & runtimeValues);
LLC_OS_ENTRY_POINT(::script_main);

sttc ::llc::err_t script_main(::llc::SRuntimeValues & runtimeValues) {
	cnst ::llc::SCommandLineArgs & args = runtimeValues.EntryPointArgs;
	::llc::SJSONFile file;
	if(2 != args.Order.size()) {
		printf("usage: %.*s [-f] [json] [-f] [patch]\ninput_json:\n%.*s\ninput_patch:\n%.*s\n", LLC_VIEW_ARGS(args.ProgramName), LLC_VIEW_ARGS(input_json), LLC_VIEW_ARGS(input_patch));
		if_fail_fe(llc::jsonParse(file.Reader, input_json));
		::llc::SJSONReader patchReader = {};
		if_fail_fe(llc::jsonParse(patchReader, input_patch));
		::llc::asc_t demoResult = {};
		if_fail_fe(::llc::jsonStringPatch(input_json, file.Reader, 0, input_patch, patchReader, 0, demoResult));
		printf("result:\n%.*s\n", LLC_VIEW_ARGS(demoResult));
		return 0 == args.Order.size() ? 0 : -1;
	}
	::llc::vcst_t input[2] = {};
	bool fromFile[2] = {};
	::llc::u2_t iOption = 0, iPositional = 0;
	for(::llc::u2_t iInput = 0; iInput < 2; ++iInput) {
		if(1 == args.Order[iInput]) {
			fromFile[iInput] = 0 != args.OptionStarts[iOption];
			if(fromFile[iInput])
				if_true_fef((args.Options[iOption].Key != ::llc::vcst_t{"f", 1}) || !args.Options[iOption].Val.size(), "%s", "Expected -f followed by a filename.");
			input[iInput] = args.Options[iOption++].Val;
		}
		else
			input[iInput] = args.Positionals[iPositional++];
	}
	::llc::vcst_t sourceText = input[0];
	if(fromFile[0]) {
		if_fail_fe(llc::jsonFileRead(file, input[0]));
		if_fail_fe(file.Bytes.slice(sourceText, 0));
	}
	else {
		if_fail_fe(llc::jsonParse(file.Reader, sourceText));
	}
	::llc::string patchBytes = {};
	if(fromFile[1]) {
		if_fail_fe(llc::fileToMemory(input[1], patchBytes));
		if_fail_fe(patchBytes.slice(input[1], 0));
	}
	::llc::SJSONReader patchReader = {};
	if_fail_fe(llc::jsonParse(patchReader, input[1]));
	::llc::asc_t output = {};
	if_fail_fe(::llc::jsonStringPatch(sourceText, file.Reader, 0, input[1], patchReader, 0, output));
	printf("%.*s\n", LLC_VIEW_ARGS(output));
	return 0;
}
