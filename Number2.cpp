#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
using namespace std;

class Observer {
public:
	virtual void onWarning(const std::string& message) {}
	virtual void onError(const std::string& message) {}
	virtual void onFatalError(const std::string& message) {}
};

class WarningObserver : public Observer {
public:
	void onWarning(const std::string& message) override { cout << message << endl; }
};

class ErrorObserver : public Observer {
public:
	void onError(const std::string& message) override {
		ofstream file;
		file.open("Number_2_File.txt", ios::app);
		if (file.is_open()) {
			file << message << " " << endl;
		}
		file.close();
	}
};
class FatalErrorObserver : public Observer {
public:
	void onFatalError(const std::string& message) override { 
		cout << message << endl; 
		ofstream file;
		file.open("Number_2_File.txt", ios::app);
		if (file.is_open()) {
			file << message << " " << endl;
		}
		file.close();
	}
};

class Publisher {
	vector<Observer*> subList;
public:
	void warning(const std::string& message) const {
		for (auto sub : subList) {
			sub->onWarning(message);
		}
	}

	void error(const std::string& message) const {
		for (auto sub : subList) {
			sub->onError(message);
		}
	}

	void fatalError(const std::string& message) const {
		for (auto sub : subList) {
			sub->onFatalError(message);
		}
	}

	void subscribe(Observer& obj) {
		subList.push_back(&obj);
	}
	void unsubscribe(Observer& obj) {
		subList.erase(remove(subList.begin(), subList.end(), &obj), subList.end());
	}
};


int main_2() {
	Publisher publisher;
	WarningObserver warningObserver;
	WarningObserver warningObserver2;
	ErrorObserver errorObserver;
	FatalErrorObserver fatalErrorObserver;

	publisher.subscribe(warningObserver);
	publisher.subscribe(warningObserver2);
	publisher.subscribe(errorObserver);
	publisher.subscribe(fatalErrorObserver);
	publisher.warning("warning");
	return 1;
}