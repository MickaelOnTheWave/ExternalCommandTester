#include <iostream>
#include <string>

#include "commandlinemanager.h"
#include "stringtools.h"
#include "tools.h"

using namespace std;

static const int OK = 0;
static const int OTHER = 1;

int main(int argc, char* argv[])
{
    CommandLineManager commandLine(argc, argv);

    commandLine.AddParameter("command", "[COMMAND]");
    commandLine.AddParameter("outputToFile", "[FILENAME]");

    commandLine.EnableHelpCommand();

    if (commandLine.HandleUnknownParameters())
        return OTHER;
    else if (commandLine.HandleHelpCommand())
        return OTHER;

    if (commandLine.HasParameter("command") == false)
    {
        commandLine.ShowUsageInformation();
        return OTHER;
    }

    const wstring wideCommand = StringTools::Utf8ToUnicode(commandLine.GetParameterValue("command"));
    const string outputFileName = commandLine.GetParameterValue("outputToFile");
    const wstring wideOutputFileName = StringTools::Utf8ToUnicode(outputFileName);

    if (outputFileName != "")
    {
        int receivedReturnCode = Tools::RunExternalCommandToFile(wideCommand, wideOutputFileName);
        cout << "Command executed. Return code : " << receivedReturnCode << endl;
        cout << "Output in file " << outputFileName << endl;
    }
    else
    {
        wstring standardOutput(L"");
        int receivedReturnCode = Tools::RunExternalCommandToBuffer(wideCommand, standardOutput);
        cout << "Command executed. Return code : " << receivedReturnCode << endl;
        cout << "Output to buffer. Buffer is :" << endl;
        wcout << standardOutput << endl;
    }

    return OK;
}

