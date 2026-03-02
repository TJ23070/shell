#include <iostream>
#include <set>
#include <string>
#include <sstream>
#include <vector>
#include <tuple>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

class Shell
{
public:
    set<string> commands{"exit", "echo", "type"}; // list of valid commands

    bool valid_command(const string &command)
    {
        /* Checks whether a command is in the set of valid commands */

        return commands.find(command) != commands.end();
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

    void type(const vector<string> &args){
        /* Looks whether the command is builtin or in the path (or neither) */

        if (args.size() < 2)
            {
                cout << "type: missing argument" << endl;
                return;
            }
            else if (valid_command(args[1]))
            {
                cout << args[1] << " is a shell builtin" << endl;
                return;
            }

            auto [found, path] = type_path(args[1]);

            if (found)
                cout << args[1] << " is " << path << endl;
            else
                cout << args[1] << ": not found" << endl;
    }

    void execute_command(vector<string> &args)
    {
        /* Executes a command given the vector of arguments*/

        if (args.empty()) return;

        else if (args[0] == "echo")
        {
            for (auto it = args.begin() + 1; it != args.end(); it++)
            {
                cout << *it << " ";
            }
            cout << endl;
        }
        else if (args[0] == "type")
        {
            type(args);   
        } else
        {
            auto [found, path] = type_path(args[0]);
            if (!found){
                    cout << args[0] << ": command not found" << endl;
                }
            else{
                if (fork() == 0){
                    vector<char*> argv;
                    for (auto &arg : args){
                        argv.push_back(const_cast<char*>(arg.c_str()));
                    }
                    argv.push_back(NULL);
                    execvp(args[0].c_str(), argv.data());
                    perror("Execution failed");
                    exit(1);
                } else{
                    wait(NULL);
                }
            }
        }
    }

    tuple<bool, string> type_path(const string &command)
    { 
        /* Checks whether a command exists in the PATH as an executable*/

        vector<string> paths = split_path(getenv("PATH"));
        for (auto &dir : paths)
        {
            string full_path = dir + "/" + command;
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
    /* Main loop for the shell */
    
    Shell shell;
    while (true)
    {
        cout << "$ ";
        string command;
        getline(cin, command);
        if (command.empty()) continue;
        vector<string> args = shell.read_command(command);
        
        if (args.empty()) continue;
        if (args[0] == "exit")
        {
            break;
        }
        else{
            shell.execute_command(args);
        }
    }

    return 0;
}
