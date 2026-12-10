//////////////////////////////////////////////////////////////////////////////
//
// This file is part of the Corona game engine.
// For overview and more information on licensing please refer to README.md
// Home page: https://github.com/coronalabs/corona
// Contact: support@coronalabs.com
//
//////////////////////////////////////////////////////////////////////////////

#include "Core/Rtt_Build.h"
#include "Rtt_CoronaBuilder.h"
#include "Rtt_LinuxConsolePlatform.h"
#include "Rtt_LinuxSimulatorView.h"
#include "Rtt_LinuxUtils.h"
#include <string>
#include <vector>
#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include "Core/Rtt_String.h"

#include "Core/Rtt_FileSystem.h"

using namespace std;

int main(int argc, const char *argv[])
{
	const char *startupPath = GetStartupPath(NULL);
	if (!startupPath)
	{
		fprintf(stderr, "ERROR: failed to locate the builder executable\n");
		return 1;
	}
	int result = 0;

	string pathToApp;
	string documentsDir;
	string temporaryDir;
	string cachesDir;
	string systemCachesDir;
	string skinDir;

	// create unique temporary dir
	const char *tmpDir = getenv("TMPDIR");
	if (tmpDir == NULL || tmpDir[0] == '\0')
	{
		tmpDir = "/tmp";
	}

	string sandboxTemplate = string(tmpDir) + "/Solar2DBuilder-XXXXXX";
	vector<char> sandboxPath(sandboxTemplate.begin(), sandboxTemplate.end());
	sandboxPath.push_back('\0');

	if (Rtt_MakeTempDirectory(sandboxPath.data()) == NULL)
	{
		fprintf(stderr, "ERROR: failed to create a temporary directory under %s\n", tmpDir);
		return 1;
	}

	const string sandboxDir(sandboxPath.data());
	documentsDir = sandboxDir + "/Documents";
	temporaryDir = sandboxDir + "/TemporaryFiles";
	cachesDir = sandboxDir + "/CachedFiles";
	systemCachesDir = sandboxDir + "/.system";

	Rtt::LinuxConsolePlatform *platform = new Rtt::LinuxConsolePlatform(pathToApp.c_str(), documentsDir.c_str(), temporaryDir.c_str(), cachesDir.c_str(), systemCachesDir.c_str(), skinDir.c_str(), startupPath);
	Rtt::LinuxPlatformServices services(platform);

	Rtt::CoronaBuilder builder(*platform, services);
	result = builder.Main(argc, argv);

	// Match the Android packager's preference, and never follow directory symlinks.
	Rtt::String retainTmpDir;
	services.GetPreference("retainBuildTmpDir", &retainTmpDir);
	if (Rtt_StringCompare(retainTmpDir, "1") == 0)
	{
		fprintf(stderr, "Retaining builder temporary directory: %s\n", sandboxDir.c_str());
	}
	else
	{
		std::error_code error;
		std::filesystem::remove_all(sandboxDir, error);
		if (error)
		{
			fprintf(stderr, "WARNING: could not remove %s: %s\n", sandboxDir.c_str(), error.message().c_str());
		}
	}

	return result;
}
