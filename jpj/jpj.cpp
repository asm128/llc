#include "llc_runtime.h"
#include "llc_file.h"
#include "llc_json.h"
#include "llc_path.h"
#include "llc_process_broker.h"

struct SProjectBuild {
	::llc::string	Key			= {};
	::llc::string	Output		= {};
	::llc::s3_t	Modified	= {};
	::llc::b8_t	Rebuilt		= {};
};

struct SBuildMachine {
	cnst ::llc::SJSONFile		* Workspace		= {};
	::llc::aobj<::llc::string>	Collections	= {};
	::llc::aobj<::llc::string>	PlatformDefines = {};
	::llc::aobj<::llc::string>	Active			= {};
	::llc::aobj<SProjectBuild>	Projects		= {};
	::llc::string				Collection		= {};
	::llc::string				Configuration	= {};
	::llc::string				Host			= {};
	::llc::string				Platform		= {};
	::llc::string				Compiler		= {};
	::llc::string				Assembler		= {};
	::llc::string				Librarian		= {};
	::llc::string				Linker			= {};
	::llc::string				OutputRoot		= {};
	::llc::string				ObjectExtension	= {};
	::llc::string				CompileCommon	= {};
	::llc::string				CompileConfiguration = {};
	::llc::string				CompileOutput	= {};
	::llc::string				CompileDefine	= {};
	::llc::string				CompileInclude	= {};
	::llc::string				ArchiveCommon	= {};
	::llc::string				ArchiveConfiguration = {};
	::llc::string				ArchiveOutput	= {};
	::llc::string				LinkCommon		= {};
	::llc::string				LinkConfiguration = {};
	::llc::string				LinkOutput		= {};
	::llc::string				LinkLibrary		= {};
	::llc::string				LinkLibraryExtension = {};
	::llc::string				LinkDynamic		= {};
	::llc::string				LinkConsole		= {};
	::llc::string				LinkWindow		= {};
	::llc::string				Target			= {};
	::llc::string				WorkspacePath	= {};
	::llc::u2_t				OutputExtensionsNode = {};
	::llc::u2_t				CountBuilt		= {};
	::llc::u2_t				CountSkipped	= {};
};

sttc ::llc::err_t jsonStringGet(cnst ::llc::SJSONFile & file, ::llc::u2_t node, ::llc::vcst_t key, ::llc::string & value) {
	::llc::err_t valueNode = {};
	if_fail_fe(valueNode = ::llc::jsonObjectValueGet(file.Reader, node, key));
	if_fail_fe(::llc::jsonObjectGetString(file.Reader, (::llc::u2_t)valueNode, value));
	rtrn 0;
}

sttc ::llc::err_t jsonArrayGet(cnst ::llc::SJSONFile & file, ::llc::u2_t node, ::llc::aobj<::llc::string> & values) {
	::llc::err_t count = {};
	if_fail_fe(count = ::llc::jsonArraySize(file.Reader, node));
	if_fail_fe(values.resize((::llc::u2_t)count));
	if_fail_fe(values.enumerate([&file, node](::llc::u2_t iValue, ::llc::string & value) -> ::llc::err_t {
		::llc::err_t valueNode = {};
		if_fail_fe(valueNode = ::llc::jsonArrayValueGet(file.Reader, node, iValue));
		if_fail_fe(::llc::jsonObjectGetString(file.Reader, (::llc::u2_t)valueNode, value));
		rtrn 0;
	}));
	rtrn 0;
}

sttc ::llc::err_t jsonStringArrayGet(cnst ::llc::SJSONFile & file, ::llc::u2_t node, ::llc::vcst_t key, ::llc::aobj<::llc::string> & values) {
	::llc::err_t arrayNode = {};
	if_fail_fe(arrayNode = ::llc::jsonObjectValueGet(file.Reader, node, key));
	rtrn jsonArrayGet(file, (::llc::u2_t)arrayNode, values);
}

sttc ::llc::err_t projectResultFind(cnst SBuildMachine & machine, ::llc::vcst_t key) {
	rtrn machine.Projects.find([&key](cnst SProjectBuild & project) { rtrn project.Key == key; });
}

sttc ::llc::err_t projectActiveFind(cnst SBuildMachine & machine, ::llc::vcst_t key) {
	rtrn machine.Active.find([&key](cnst ::llc::string & active) { rtrn active == key; });
}

sttc ::llc::err_t projectManifestFind(cnst SBuildMachine & machine, ::llc::vcst_t preferredCollection, ::llc::vcst_t projectName, ::llc::string & owner, ::llc::string & manifest) {
	manifest.clear();
	if_fail_fe(::llc::append_strings(manifest, preferredCollection, '/', projectName, "/build_project.json"));
	::llc::s3_t modified = {};
	if(0 == ::llc::fileLastWriteTime(manifest, modified)) {
		if_fail_fe(owner.append(preferredCollection));
		rtrn 0;
	}

	::llc::u2_t matches = {};
	if_fail_fe(machine.Collections.for_each([&](cnst ::llc::string & collection) -> ::llc::err_t {
		::llc::string candidate = {};
		if_fail_fe(::llc::append_strings(candidate, collection, '/', projectName, "/build_project.json"));
		if(0 != ::llc::fileLastWriteTime(candidate, modified))
			rtrn 0;
		++matches;
		owner = collection;
		manifest = candidate;
		rtrn 0;
	}));
	if_true_fef(1 != matches, "Project '%.*s' has %u matching manifests.", LLC_VIEW_ARGS(projectName), matches);
	rtrn 0;
}

sttc ::llc::err_t toolRun(::llc::vcst_t application, ::llc::vcst_t arguments) {
	::llc::au0_t request = {};
	::llc::as0_t environment = {};
	::llc::aobj<::llc::vcst_t> environmentViews = {};
	if_fail_fe(::llc::viewsFromEnvp(environmentViews, environ));
	if_fail_fe(::llc::environmentBlock(environment, environmentViews));
	if_fail_fe(request.append((cnst ::llc::u0_t*)environment.begin(), environment.size()));
	::llc::string commandLine = {};
	if_fail_fe(::llc::append_strings(commandLine, '"', application, '"'));
	if(arguments.size())
		if_fail_fe(::llc::append_strings(commandLine, ' ', arguments));
	::llc::SProcessBroker broker = {};
	::llc::err_t handle = {};
	if_fail_fe(handle = ::llc::processBrokerCreate(broker, request, application, commandLine));
	cnst ::llc::err_t runResult = ::llc::processBrokerRun(broker, handle);
	::llc::vcu0_t output = {}, errors = {};
	cnst ::llc::err_t readResult = ::llc::processBrokerRead(broker, handle, output, errors);
	if(output.size())
		fwrite(output.begin(), 1, output.size(), stdout);
	if(errors.size())
		fwrite(errors.begin(), 1, errors.size(), stderr);
	::llc::u2_t processId = {}, exitCode = {};
	cnst ::llc::err_t infoResult = ::llc::processBrokerInfo(broker, handle, processId, exitCode);
	if_fail_fe(::llc::processBrokerClose(broker, handle));
	if_fail_fe(runResult);
	if_fail_fe(readResult);
	if_fail_fe(infoResult);
	if_true_fef(exitCode, "Tool '%.*s' exited with code %u.", LLC_VIEW_ARGS(application), exitCode);
	rtrn 0;
}

sttc ::llc::err_t projectBuild(SBuildMachine & machine, ::llc::vcst_t preferredCollection, ::llc::vcst_t projectName) {
	::llc::string owner = {}, manifestPath = {};
	if_fail_fe(projectManifestFind(machine, preferredCollection, projectName, owner, manifestPath));
	::llc::string projectKey = {};
	if_fail_fe(::llc::append_strings(projectKey, owner, '_', projectName, '_', machine.Platform, '_', machine.Configuration));
	::llc::err_t projectIndex = projectResultFind(machine, projectKey);
	if(0 <= projectIndex)
		rtrn projectIndex;
	if_true_fef(0 <= projectActiveFind(machine, projectKey), "Dependency cycle at '%.*s'.", LLC_VIEW_ARGS(projectKey));
	if_fail_fe(machine.Active.push_back(projectKey));

	::llc::SJSONFile manifest = {};
	if_fail_fef(::llc::jsonFileRead(manifest, manifestPath), "Failed to load '%.*s'.", LLC_VIEW_ARGS(manifestPath));
	::llc::aobj<::llc::string> dependencies = {};
	if_fail_fe(jsonStringArrayGet(manifest, 0, "depends", dependencies));
	::llc::aobj<::llc::u2_t> dependencyResults = {};
	if_fail_fe(dependencyResults.resize(dependencies.size()));
	if_fail_fe(dependencies.enumerate([&](::llc::u2_t iDependency, cnst ::llc::string & dependency) -> ::llc::err_t {
		::llc::err_t dependencyIndex = {};
		if_fail_fe(dependencyIndex = projectBuild(machine, owner, dependency));
		dependencyResults[iDependency] = (::llc::u2_t)dependencyIndex;
		rtrn 0;
	}));

	::llc::string projectType = {}, projectInterface = {}, outputExtension = {}, outputDirectory = {}, outputPath = {}, intermediateDirectory = {};
	if_fail_fe(jsonStringGet(manifest, 0, "project_type", projectType));
	if_fail_fe(jsonStringGet(manifest, 0, "interface", projectInterface));
	if_fail_fe(jsonStringGet(*machine.Workspace, machine.OutputExtensionsNode, projectType, outputExtension));
	if_fail_fe(::llc::append_strings(outputDirectory, machine.OutputRoot, '.', machine.Configuration));
	if_fail_fe(::llc::append_strings(outputPath, outputDirectory, '/', projectName, outputExtension));
	if_fail_fe(::llc::append_strings(intermediateDirectory, "obj/", machine.OutputRoot, '.', machine.Configuration, '/', projectName));
	::llc::aobj<::llc::string> sources = {}, headers = {}, inputs = {}, definitions = {}, includeDirectories = {}, libraries = {};
	if_fail_fe(jsonStringArrayGet(manifest, 0, "sources", sources));
	if_fail_fe(jsonStringArrayGet(manifest, 0, "headers", headers));
	if_fail_fe(jsonStringArrayGet(manifest, 0, "inputs", inputs));
	if_fail_fe(jsonStringArrayGet(manifest, 0, "defines", definitions));
	if_fail_fe(jsonStringArrayGet(manifest, 0, "include_dirs", includeDirectories));
	if_fail_fe(jsonStringArrayGet(manifest, 0, "libraries", libraries));

	::llc::s3_t outputTime = {};
	bool rebuild = 0 != ::llc::fileLastWriteTime(outputPath, outputTime);
	::llc::s3_t inputTime = {};
	if_fail_fef(::llc::fileLastWriteTime(manifestPath, inputTime), "Missing project manifest '%.*s'.", LLC_VIEW_ARGS(manifestPath));
	rebuild |= inputTime > outputTime;
	if_fail_fef(::llc::fileLastWriteTime(machine.WorkspacePath, inputTime), "Missing workspace manifest '%.*s'.", LLC_VIEW_ARGS(machine.WorkspacePath));
	rebuild |= inputTime > outputTime;
	if_fail_fe(sources.for_each([&](cnst ::llc::string & sourcePath) -> ::llc::err_t {
		if_fail_fef(::llc::fileLastWriteTime(sourcePath, inputTime), "Missing source '%.*s'.", LLC_VIEW_ARGS(sourcePath));
		rebuild |= inputTime > outputTime;
		rtrn 0;
	}));
	if_fail_fe(headers.for_each([&](cnst ::llc::string & headerPath) -> ::llc::err_t {
		if_fail_fef(::llc::fileLastWriteTime(headerPath, inputTime), "Missing header '%.*s'.", LLC_VIEW_ARGS(headerPath));
		rebuild |= inputTime > outputTime;
		rtrn 0;
	}));
	if_fail_fe(inputs.for_each([&](cnst ::llc::string & inputPath) -> ::llc::err_t {
		if_fail_fef(::llc::fileLastWriteTime(inputPath, inputTime), "Missing project input '%.*s'.", LLC_VIEW_ARGS(inputPath));
		rebuild |= inputTime > outputTime;
		rtrn 0;
	}));
	if_fail_fe(dependencyResults.for_each([&](::llc::u2_t dependencyIndex) -> ::llc::err_t {
		cnst SProjectBuild & dependency = machine.Projects[dependencyIndex];
		rebuild |= dependency.Rebuilt || dependency.Modified > outputTime;
		rtrn 0;
	}));

	if(rebuild) {
		always_printf("BUILD %.*s %.*s", LLC_VIEW_ARGS(projectName), LLC_VIEW_ARGS(machine.Configuration));
		if_fail_fe(::llc::pathCreate(outputDirectory));
		if_fail_fe(::llc::pathCreate(intermediateDirectory));
		::llc::aobj<::llc::string> objects = {};
		if_fail_fe(sources.for_each([&](cnst ::llc::string & sourcePath) -> ::llc::err_t {
			::llc::vcst_t stem = {};
			if_fail_fe(::llc::pathStem(sourcePath, stem));
			::llc::string objectPath = {}, arguments = {};
			if_fail_fe(::llc::append_strings(objectPath, intermediateDirectory, '/', stem, machine.ObjectExtension));
			if_fail_fe(::llc::append_strings(arguments, machine.CompileCommon, ' ', machine.CompileConfiguration));
			if_fail_fe(machine.PlatformDefines.for_each([&arguments, &machine](cnst ::llc::string & definition) { rtrn ::llc::append_strings(arguments, ' ', machine.CompileDefine, '"', definition, '"'); }));
			if_fail_fe(definitions.for_each([&arguments, &machine](cnst ::llc::string & definition) { rtrn ::llc::append_strings(arguments, ' ', machine.CompileDefine, '"', definition, '"'); }));
			if_fail_fe(includeDirectories.for_each([&arguments, &machine](cnst ::llc::string & includeDirectory) { rtrn ::llc::append_strings(arguments, ' ', machine.CompileInclude, '"', includeDirectory, '"'); }));
			if_fail_fe(::llc::append_strings(arguments, ' ', machine.CompileOutput, '"', objectPath, "\" \"", sourcePath, '"'));
			if_fail_fe(::toolRun(machine.Compiler, arguments));
			if_fail_fe(objects.push_back(objectPath));
			rtrn 0;
		}));
		::llc::string linkArguments = {};
		if(projectType == "StaticLibrary") {
			if_fail_fe(::llc::append_strings(linkArguments, machine.ArchiveCommon, ' ', machine.ArchiveConfiguration, ' ', machine.ArchiveOutput, '"', outputPath, '"'));
		}
		else {
			if_fail_fe(::llc::append_strings(linkArguments, machine.LinkCommon, ' ', machine.LinkConfiguration, ' ', machine.LinkOutput, '"', outputPath, '"'));
			if(projectType == "DynamicLibrary") {
				if_fail_fe(::llc::append_strings(linkArguments, ' ', machine.LinkDynamic));
			}
			if_fail_fe(::llc::append_strings(linkArguments, ' ', projectInterface == "console" ? machine.LinkConsole : machine.LinkWindow));
		}
		if_fail_fe(objects.for_each([&linkArguments](cnst ::llc::string & objectPath) { rtrn ::llc::append_strings(linkArguments, " \"", objectPath, '"'); }));
		if(projectType != "StaticLibrary") {
			if_fail_fe(dependencyResults.for_each([&](::llc::u2_t dependencyIndex) { rtrn ::llc::append_strings(linkArguments, " \"", machine.Projects[dependencyIndex].Output, '"'); }));
			if_fail_fe(libraries.for_each([&](cnst ::llc::string & library) { rtrn ::llc::append_strings(linkArguments, ' ', machine.LinkLibrary, library, machine.LinkLibraryExtension); }));
		}
		if_fail_fe(::toolRun(projectType == "StaticLibrary" ? machine.Librarian : machine.Linker, linkArguments));
		if_fail_fef(::llc::fileLastWriteTime(outputPath, outputTime), "Build succeeded without output '%.*s'.", LLC_VIEW_ARGS(outputPath));
		++machine.CountBuilt;
	}
	else {
		always_printf("SKIP  %.*s %.*s", LLC_VIEW_ARGS(projectName), LLC_VIEW_ARGS(machine.Configuration));
		++machine.CountSkipped;
	}

	if_fail_fe(machine.Active.pop_back());
	SProjectBuild result = {};
	result.Key = projectKey;
	result.Output = outputPath;
	result.Modified = outputTime;
	result.Rebuilt = rebuild;
	if_fail_fe(projectIndex = machine.Projects.push_back(result));
	rtrn projectIndex;
}

sttc ::llc::err_t jpjMain(::llc::SRuntimeValues & runtimeValues);
LLC_OS_ENTRY_POINT(::jpjMain);

sttc ::llc::err_t jpjMain(::llc::SRuntimeValues & runtimeValues) {
	cnst ::llc::SCommandLineArgs & arguments = runtimeValues.EntryPointArgs;
	if_true_fef(arguments.Options.size() || arguments.Positionals.size() > 1, "usage: %.*s [build_selected.json]", LLC_VIEW_ARGS(arguments.ProgramName));
	cnst ::llc::vcst_t selectionPath = arguments.Positionals.size() ? arguments.Positionals[0] : ::llc::vcst_t{"build_selected.json"};
	::llc::SJSONFile selection = {};
	if_fail_fe(::llc::jsonFileRead(selection, selectionPath));
	::llc::string workspacePath = {};
	if_fail_fe(jsonStringGet(selection, 0, "workspace_file", workspacePath));

	SBuildMachine machine = {};
	::llc::err_t currentNode = {};
	if_fail_fe(currentNode = ::llc::jsonObjectValueGet(selection.Reader, 0, "current"));
	if_fail_fe(jsonStringGet(selection, (::llc::u2_t)currentNode, "platform", machine.Platform));
	if_fail_fe(jsonStringGet(selection, (::llc::u2_t)currentNode, "collection", machine.Collection));
	if_fail_fe(jsonStringGet(selection, (::llc::u2_t)currentNode, "configuration", machine.Configuration));
	if_fail_fe(jsonStringGet(selection, (::llc::u2_t)currentNode, "target", machine.Target));

	::llc::SJSONFile workspace = {};
	if_fail_fe(::llc::jsonFileRead(workspace, workspacePath));
	machine.Workspace = &workspace;
	machine.WorkspacePath = workspacePath;
	if_fail_fe(jsonStringArrayGet(workspace, 0, "collections", machine.Collections));
	if_true_fef(0 > machine.Collections.find([&machine](cnst ::llc::string & collection) { rtrn collection == machine.Collection; }), "Unknown collection '%.*s'.", LLC_VIEW_ARGS(machine.Collection));
	::llc::aobj<::llc::string> configurations = {};
	if_fail_fe(jsonStringArrayGet(workspace, 0, "configurations", configurations));
	if_true_fef(0 > configurations.find([&machine](cnst ::llc::string & configuration) { rtrn configuration == machine.Configuration; }), "Unknown configuration '%.*s'.", LLC_VIEW_ARGS(machine.Configuration));
	::llc::err_t platformsNode = {}, platformNode = {}, toolchainsNode = {}, selectedToolchainNode = {}, operationToolchainNode = {}, toolsNode = {}, compileNode = {}, archiveNode = {}, linkNode = {};
	if_fail_fe(platformsNode = ::llc::jsonObjectValueGet(workspace.Reader, 0, "platforms"));
	if_fail_fef(platformNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)platformsNode, machine.Platform), "Unknown platform '%.*s'.", LLC_VIEW_ARGS(machine.Platform));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)platformNode, "host", machine.Host));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)platformNode, "output", machine.OutputRoot));
	if_fail_fe(jsonStringArrayGet(workspace, (::llc::u2_t)platformNode, "defines", machine.PlatformDefines));
	::llc::string toolchainName = {}, baseToolchain = {};
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)platformNode, "toolchain", toolchainName));
	if_fail_fe(toolchainsNode = ::llc::jsonObjectValueGet(workspace.Reader, 0, "toolchains"));
	if_fail_fe(selectedToolchainNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)toolchainsNode, toolchainName));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)selectedToolchainNode, "base", baseToolchain));
	operationToolchainNode = selectedToolchainNode;
	if(baseToolchain.size())
		if_fail_fe(operationToolchainNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)toolchainsNode, baseToolchain));
	if_fail_fe(toolsNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)selectedToolchainNode, "tools"));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)toolsNode, "compiler", machine.Compiler));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)toolsNode, "assembler", machine.Assembler));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)toolsNode, "librarian", machine.Librarian));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)toolsNode, "linker", machine.Linker));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)operationToolchainNode, "object_extension", machine.ObjectExtension));
	if_fail_fe(machine.OutputExtensionsNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)operationToolchainNode, "output_extensions"));
	if_fail_fe(compileNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)operationToolchainNode, "compile"));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)compileNode, "common", machine.CompileCommon));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)compileNode, machine.Configuration, machine.CompileConfiguration));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)compileNode, "output", machine.CompileOutput));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)compileNode, "define", machine.CompileDefine));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)compileNode, "include", machine.CompileInclude));
	if_fail_fe(archiveNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)operationToolchainNode, "archive"));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)archiveNode, "common", machine.ArchiveCommon));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)archiveNode, machine.Configuration, machine.ArchiveConfiguration));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)archiveNode, "output", machine.ArchiveOutput));
	if_fail_fe(linkNode = ::llc::jsonObjectValueGet(workspace.Reader, (::llc::u2_t)operationToolchainNode, "link"));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, "common", machine.LinkCommon));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, machine.Configuration, machine.LinkConfiguration));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, "output", machine.LinkOutput));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, "library", machine.LinkLibrary));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, "library_extension", machine.LinkLibraryExtension));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, "DynamicLibrary", machine.LinkDynamic));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, "console", machine.LinkConsole));
	if_fail_fe(jsonStringGet(workspace, (::llc::u2_t)linkNode, "window", machine.LinkWindow));
#if defined(LLC_WINDOWS)
	if_true_fef(machine.Host != "windows", "Platform '%.*s' requires host '%.*s', current host is Windows.", LLC_VIEW_ARGS(machine.Platform), LLC_VIEW_ARGS(machine.Host));
#elif defined(LLC_LINUX)
	if_true_fef(machine.Host != "linux", "Platform '%.*s' requires host '%.*s', current host is Linux.", LLC_VIEW_ARGS(machine.Platform), LLC_VIEW_ARGS(machine.Host));
#endif

	always_printf("JPJ platform:%.*s collection:%.*s target:%.*s configuration:%.*s", LLC_VIEW_ARGS(machine.Platform), LLC_VIEW_ARGS(machine.Collection), LLC_VIEW_ARGS(machine.Target), LLC_VIEW_ARGS(machine.Configuration));
	if(machine.Target.size()) {
		if_fail_fe(projectBuild(machine, machine.Collection, machine.Target));
	}
	else {
		::llc::string collectionPath = {};
		if_fail_fe(::llc::append_strings(collectionPath, machine.Collection, "/build_collection.json"));
		::llc::SJSONFile collection = {};
		if_fail_fe(::llc::jsonFileRead(collection, collectionPath));
		::llc::aobj<::llc::string> roots = {};
		if_fail_fe(jsonArrayGet(collection, 0, roots));
		if_fail_fe(roots.for_each([&](cnst ::llc::string & root) { rtrn projectBuild(machine, machine.Collection, root); }));
	}
	always_printf("JPJ completed. built:%u skipped:%u projects:%u", machine.CountBuilt, machine.CountSkipped, machine.Projects.size());
	rtrn 0;
}
