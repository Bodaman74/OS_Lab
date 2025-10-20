#include <iostream>
#include <signal.h>
#include <sys/wait.h>
#include <fstream>
#include <ctime>
#include "command.h"
#include "tokenizer.h"  // This include is crucial!

using namespace std;

ofstream logfile;

void sigchldHandler(int sig) {
    int status;
    pid_t pid;
    time_t now;
    
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        now = time(nullptr);
        logfile << "Child process " << pid << " terminated at " << ctime(&now);
        logfile.flush();
    }
}

int main() {
    // Open log file
    logfile.open("shell.log", ios::app);
    if (!logfile) {
        cerr << "Warning: Could not open log file" << endl;
    }
    
    // Ignore Ctrl-C in shell
    signal(SIGINT, SIG_IGN);
    
    // Handle child termination for logging
    struct sigaction sa;
    sa.sa_handler = sigchldHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, nullptr);
    
    cout << "Mini Shell Started. Type 'exit' to quit." << endl;
    
    string input;
    Command cmd;
    
    while (true) {
        cout << "myshell> ";
        getline(cin, input);
        
        if (cin.eof()) {
            cout << "\nGood bye!!" << endl;
            break;
        }
        
        if (input.empty()) {
            continue;
        }
        
        // Tokenize input - this should now work without errors
        vector<string> tokens = tokenize(input);
        
        if (tokens.empty()) {
            continue;
        }
        
        // Parse and execute command
        cmd.parse(tokens);
        cmd.execute();
    }
    
    logfile.close();
    return 0;
}
