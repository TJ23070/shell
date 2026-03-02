#include <iostream>
#include <set>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

class Shell
{
public:
    set<string> commands{"exit", "echo", "type"}; // list of valid commands

    bool valid_command(string &command)
    {
        /* Checks whether a command is in the set of valid commands */

        if (commands.find(command) != commands.end())
        {
            return true;
        }
        return false;
    }

    vector<string> read_command(string &command)
    {
        /* Parses a command string into vector of arguments*/

        vector<string> args;
        stringstream ss(command);
        string arg;
        while (ss >> arg)
        {
            args.push_back(arg);
        }
        return args;
    }

    void execute_command(vector<string> &args)
    {
        /* Executes a command given the vector of arguments*/

        if (args[0] == "echo")
        {
            for (auto it = args.begin() + 1; it != args.end(); it++)
            {
                cout << *it << " ";
            }
            cout << endl;
        }
        else if (args[0] == "type")
        {
            if (args.size() < 2)
            {
                cout << "type: Missing argument" << endl;
                return;
            }
            else
            {
                if (valid_command(args[1]))
                {
                    cout << args[1] << " is a shell builtin" << endl;
                }
                else
                {
                    cout << args[1] << ": not found" << endl;
                }
            }
        }
    }
};

int main()
{
    Shell shell;
    while (true)
    {
        cout << "$ ";
        string command;
        getline(cin, command);
        vector<string> args = shell.read_command(command);

        if (!shell.valid_command(args[0]))
        {
            cout << args[0] << ": Invalid command" << endl;
            continue;
        }
        else if (args[0] == "exit")
        {
            break;
        }
        else
        {
            shell.execute_command(args);
        }
    }

    return 0;
}
