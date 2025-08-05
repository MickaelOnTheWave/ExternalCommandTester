#include <iostream>
#include <string>
#include <commandlinemanager.h>
#include <tools.h>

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

    string command = commandLine.GetParameterValue("command");
    string outputFileName = commandLine.GetParameterValue("outputToFile");

    if (outputFileName != "")
    {
        int receivedReturnCode = Tools::RunExternalCommandToFile(command, outputFileName);
        cout << "Command executed. Return code : " << receivedReturnCode << endl;
        cout << "Output in file " << outputFileName << endl;
    }
    else
    {
        string standardOutput("");
        int receivedReturnCode = Tools::RunExternalCommandToBuffer(command, standardOutput);
        cout << "Command executed. Return code : " << receivedReturnCode << endl;
        cout << "Output to buffer. Buffer is :" << endl;
        cout << standardOutput << endl;
    }

    return OK;
}

