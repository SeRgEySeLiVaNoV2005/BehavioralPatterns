#include <iostream>
#include <fstream>
using namespace std;

class LogCommand {
public:
    virtual ~LogCommand() = default;
    virtual void print(const string& message) = 0;
};


class MessagePrintInConsole : public LogCommand{
public:
    void print(const string& message) override {
        cout << message << endl;
    }
};

class MessagePrintInFile : public LogCommand {
public:
    void print(const string& message) override {
        ofstream file;
        file.open("Number_1_File.txt");
        if (file.is_open())
        {
            file << message << std::endl;
        }
        file.close();
    }
};

void print(LogCommand& obj, string message) {
    obj.print(message);
}

int main_1() {
    MessagePrintInConsole consolePrint;
    MessagePrintInFile filePrint;

    consolePrint.print("Console");
    filePrint.print("File");

    print(consolePrint, "Console");
    return 1;
}