#include <iostream>
#include <set>
#include <string>
#include <sstream>
#include <vector>
#include <tuple>
#include <unistd.h>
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

    vector<string> split_path(const string &path)
    {
        /* Splits a PATH string into vector of directories */

        vector<string> paths;
        stringstream ss(path);
        string dir;
        while (getline(ss, dir, ':'))
        {
            paths.push_back(dir);
        }
        return paths;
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
                else if (get<0>(type_path(args))){
                    cout << args[1] <<" is " << get<1>(type_path(args)) << endl;
                }
                else
                {
                    cout << args[1] << ": not found" << endl;
                }
            }
        }
    }

    tuple<bool, string> type_path(vector<string> &args)
    {
        vector<string> paths = split_path(getenv("PATH"));
        for (auto &dir : paths)
        {
            string full_path = dir + "/" + args[1];
            if (access(full_path.c_str(), X_OK) == 0)
            {
                return make_tuple(true, full_path);
            }
        }
        return make_tuple(false, "");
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

        if (args.empty()) continue;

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
