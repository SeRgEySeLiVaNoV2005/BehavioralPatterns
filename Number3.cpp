#include <iostream>
#include <exception>
#include <fstream>
using namespace std;

enum class Type {
    Warning,
    Error,
    FatalError,
    Unknown
};
class LogMessage {
public:
    LogMessage(Type _type, string _message) :__type(_type), __message(_message) {};
    Type type() const { return __type; };
    const string& message() const{ return __message; };
private:
    Type __type;
    string __message;
};

class LogHandler {
public:
    LogHandler* next_ = nullptr;
    LogHandler* setNext(LogHandler* next) {
        next_ = next;
        return next_;
    }

    virtual void handle(const LogMessage& obj) {
        if (next_) {
            next_->handle(obj);
        }
    }
};

class WarningMessage : public LogHandler {
public:
    void handle(const LogMessage& obj) override {
        if (obj.type() == Type::Warning){
            cout << "Warming " << obj.message() << endl;
        }
        else {
            LogHandler::handle(obj);
        }
    }
};

class ErrorMessage : public LogHandler {
public:
    void handle(const LogMessage& obj) override {
        if (obj.type() == Type::Error) {
            ofstream file;
            file.open("Number_3_File.txt", ios::app);
            if (file.is_open()) {
                file << "Error " << obj.message() << endl;
            }
            file.close();
        }
        else {
            LogHandler::handle(obj);
        }
    }
};
class FatalErrorMessage : public LogHandler {
public:
    void handle(const LogMessage& obj) override {
        if (obj.type() == Type::FatalError) {
            throw("Fatal " + obj.message());
        }
        else {
            LogHandler::handle(obj);
        }
    }
};
class UnknownMessage : public LogHandler {
public:
    void handle(const LogMessage& obj) override {
        throw("Unknown " + obj.message());
    }
};


int main() {
    FatalErrorMessage fatal;
    ErrorMessage error;
    WarningMessage warn;
    UnknownMessage unknown;

    fatal.setNext(&error);
    error.setNext(&warn);
    warn.setNext(&unknown);

    try {
        LogMessage msg(Type::Error, "Database connection lost");
        fatal.handle(msg);
    }
    catch (const exception& e) {
        cout << "Caught: " << e.what() << endl;
    }

    return 0;
}