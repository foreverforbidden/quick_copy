#include <windows.h>
#include <shellapi.h>
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

using namespace std;

int main() {
    namespace fs = std::filesystem;

    fs::path optionsDir = "options";
    fs::path targetFile = optionsDir / "target.txt";

    if (!fs::exists(optionsDir)) {
        fs::create_directory(optionsDir);
    }

    if (!fs::exists(targetFile)) {
	string x = "";
        ofstream out(targetFile);
	cout << "name of ps1 (without .ps1 at the end)?: \n";
	cin >> x;
        out << "powershell -noexit -File " << x << ".ps1\n";
        out.close();
    }

    ifstream file(targetFile);
    if (!file) {
        cerr << "Failed to open " << targetFile << '\n';
        return 1;
    }

    string command;
    getline(file, command);

    if (command.empty()) {
        cerr << "Command file is empty\n";
        return 1;
    }

    ShellExecuteA(NULL, "open", "powershell.exe", 	command.c_str(), NULL, SW_SHOW);
    return 0;
}
