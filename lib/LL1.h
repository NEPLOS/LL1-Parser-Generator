
#include <unordered_map>
#include <string>
#include <vector>
#include <unordered_set>
#include <iostream>

class LL1
{
public:

    std::unordered_map<char , std::vector<std::string>> grammar;
    std::unordered_map<char , std::unordered_set<char>> first;
    std::unordered_map<char , std::unordered_set<char>> follow;

    std::unordered_set<char> stackSetGeneral;
    std::unordered_set<char> stackSetLamdba;


    std::vector<char> stack;
    char lookAhead;

    int terminalNumber = 0;
    int variableNumber = 0;

    std::string** table = nullptr;

    bool checkLL1();
    void loadGrammar(std::string path);
    void initTable();
    void makeTable();
    void fillTable();

    int returnTerminalIndex(char terminal);


    bool isItATerminal(char c);


    void printGrammar();
    void printFirst();
    void printFollow();
    void printTable();
    void printStack();

    void parser(char startingSymbol , std::string input);

    void setNumbers();
    bool checkForLL1();
    void parseData();
    void makeFirst();
    void makefollow();
    bool doesItGoesToLambda(char left);
    bool doesItHaveLambda(char left);

    int getMapElementIndex(char key);

    bool doesItGoesToTerminal(char left , int grammarIndex , char terminal , std::unordered_set<char>& tempSet);

    void firsts(char left , std::unordered_set<char>& vec);
    void follows(char left , std::unordered_set<char>& vec);
    void followCleanUp(char left);
    void printSet(char left);
};
