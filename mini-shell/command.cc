#include "command.h"
#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <cstring>
#include <cstdlib>
#include <cerrno>

using namespace std;

Command::Command() {
    clear();
}

void Command::clear() {
    _simpleCommands.clear();
    _outFile.clear();
    _inputFile.clear();
    _errFile.clear();
    _background = false;
    _append = false;
}

void Command::parse(const vector<string>& tokens) {
    clear();
    
    SimpleCommand currentCmd;
    
    for (size_t i = 0; i < tokens.size(); i++) {
        const string& token = tokens[i];
        
        if (token == "|") {
            if (!currentCmd._arguments.empty()) {
                _simpleCommands.push_back(currentCmd);
                currentCmd.clear();
            }
        }
        else if (token == ">") {
            if (i + 1 < tokens.size()) {
                _outFile = tokens[++i];
                _append = false;
            }
        }
        else if (token == ">>") {
            if (i + 1 < tokens.size()) {
                _outFile = tokens[++i];
                _append = true;
            }
        }
        else if (token == "<") {
            if (i + 1 < tokens.size()) {
                _inputFile = tokens[++i];
            }
        }
        else if (token == "2>") {
            if (i + 1 < tokens.size()) {
                _errFile = tokens[++i];
            }
        }
        else if (token == "&") {
            _background = true;
        }
        else {
            currentCmd._arguments.push_back(token);
        }
    }
    
    if (!currentCmd._arguments.empty()) {
        _simpleCommands.push_back(currentCmd);
    }
}

bool Command::isBuiltInCommand() {
    if (_simpleCommands.empty() || _simpleCommands[0]._arguments.empty()) {
        return false;
    }
    
    const string& cmd = _simpleCommands[0]._arguments[0];
    return cmd == "exit" || cmd == "cd";
}

void Command::executeBuiltIn() {
    const SimpleCommand& cmd = _simpleCommands[0];
    const string& name = cmd._arguments[0];
    
    if (name == "exit") {
        cout << "Good bye!!" << endl;
        exit(0);
    }
    else if (name == "cd") {
        const char* path = nullptr;
        
        if (cmd._arguments.size() > 1) {
            path = cmd._arguments[1].c_str();
        } else {
            path = getenv("HOME");
            if (!path) {
                cerr << "cd: HOME environment variable not set" << endl;
                return;
            }
        }
        
        if (chdir(path) != 0) {
            perror("cd");
        }
    }
}

void Command::execute() {
    if (_simpleCommands.empty()) {
        return;
    }
    
    if (isBuiltInCommand()) {
        executeBuiltIn();
        return;
    }
    
    if (_simpleCommands.size() == 1) {
        executeSingleCommand();
    } else {
        executePipedCommands();
    }
}

void Command::executeSingleCommand() {
    pid_t pid = fork();
    
    if (pid == 0) {
        if (!_inputFile.empty()) {
            int fd = open(_inputFile.c_str(), O_RDONLY);
            if (fd < 0) {
                perror("open input");
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        
        if (!_outFile.empty()) {
            int flags = O_WRONLY | O_CREAT;
            flags |= _append ? O_APPEND : O_TRUNC;
            
            int fd = open(_outFile.c_str(), flags, 0644);
            if (fd < 0) {
                perror("open output");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        
        if (!_errFile.empty()) {
            int fd = open(_errFile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                perror("open error");
                exit(1);
            }
            dup2(fd, STDERR_FILENO);
            close(fd);
        }
        
        const SimpleCommand& sc = _simpleCommands[0];
        vector<char*> args;
        for (const auto& arg : sc._arguments) {
            args.push_back(const_cast<char*>(arg.c_str()));
        }
        args.push_back(nullptr);
        
        execvp(args[0], args.data());
        cerr << "Command not found: " << args[0] << endl;
        exit(1);
    }
    else if (pid > 0) {
        if (!_background) {
            int status;
            waitpid(pid, &status, 0);
        } else {
            cout << "Background process PID: " << pid << endl;
        }
    }
    else {
        perror("fork");
    }
}

void Command::executePipedCommands() {
    int numCommands = _simpleCommands.size();
    vector<pid_t> pids(numCommands);
    vector<int> pipes((numCommands - 1) * 2);
    
    for (int i = 0; i < numCommands - 1; i++) {
        if (pipe(pipes.data() + i * 2) < 0) {
            perror("pipe");
            return;
        }
    }
    
    for (int i = 0; i < numCommands; i++) {
        pids[i] = fork();
        
        if (pids[i] == 0) {
            if (i > 0) {
                dup2(pipes[(i-1)*2], STDIN_FILENO);
            } else if (!_inputFile.empty()) {
                int fd = open(_inputFile.c_str(), O_RDONLY);
                if (fd >= 0) {
                    dup2(fd, STDIN_FILENO);
                    close(fd);
                }
            }
            
            if (i < numCommands - 1) {
                dup2(pipes[i*2 + 1], STDOUT_FILENO);
            } else if (!_outFile.empty()) {
                int flags = O_WRONLY | O_CREAT;
                flags |= _append ? O_APPEND : O_TRUNC;
                int fd = open(_outFile.c_str(), flags, 0644);
                if (fd >= 0) {
                    dup2(fd, STDOUT_FILENO);
                    close(fd);
                }
            }
            
            for (int j = 0; j < (numCommands - 1) * 2; j++) {
                close(pipes[j]);
            }
            
            const SimpleCommand& sc = _simpleCommands[i];
            vector<char*> args;
            for (const auto& arg : sc._arguments) {
                args.push_back(const_cast<char*>(arg.c_str()));
            }
            args.push_back(nullptr);
            
            execvp(args[0], args.data());
            cerr << "Command not found: " << args[0] << endl;
            exit(1);
        }
        else if (pids[i] < 0) {
            perror("fork");
            return;
        }
    }
    
    for (int i = 0; i < (numCommands - 1) * 2; i++) {
        close(pipes[i]);
    }
    
    if (!_background) {
        for (int i = 0; i < numCommands; i++) {
            waitpid(pids[i], nullptr, 0);
        }
    } else {
        cout << "Background process group PIDs: ";
        for (int i = 0; i < numCommands; i++) {
            cout << pids[i] << " ";
        }
        cout << endl;
    }
}

void Command::print() {
    for (size_t i = 0; i < _simpleCommands.size(); i++) {
        cout << "Command " << i << ": ";
        for (const auto& arg : _simpleCommands[i]._arguments) {
            cout << arg << " ";
        }
        cout << endl;
    }
    
    if (!_inputFile.empty()) cout << "Input: " << _inputFile << endl;
    if (!_outFile.empty()) cout << "Output: " << _outFile << (_append ? " (append)" : " (truncate)") << endl;
    if (!_errFile.empty()) cout << "Error: " << _errFile << endl;
    if (_background) cout << "Background: yes" << endl;
}
