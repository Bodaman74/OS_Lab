#ifndef COMMAND_H
#define COMMAND_H

#include <vector>
#include <string>

struct SimpleCommand {
    std::vector<std::string> _arguments;
    
    SimpleCommand() = default;
    void clear() { _arguments.clear(); }
};

struct Command {
    std::vector<SimpleCommand> _simpleCommands;
    std::string _outFile;
    std::string _inputFile;
    std::string _errFile;
    bool _background;
    bool _append;
    
    Command();
    void clear();
    void parse(const std::vector<std::string>& tokens);
    void execute();
    void print();
    
private:
    bool isBuiltInCommand();
    void executeBuiltIn();
    void executeSingleCommand();
    void executePipedCommands();
};

#endif
