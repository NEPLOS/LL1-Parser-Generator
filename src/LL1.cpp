
#include "../lib/LL1.h"

bool LL1::checkLL1()
{

    printGrammar();

    makeFirst();
    printFirst();

    makefollow();
    printFollow();

    if (!checkForLL1())
    {
        std::cout << "\n this grammar isn't LL1 \n";
        exit(0);
    }
    else
    {
        std::cout << "\n--grammar is indeed LL1--\n\n";
    }
    
    
    makeTable();
    printTable();

    return true;
};

void LL1::initTable()
{
    table = new std::string* [variableNumber];

    for (int i = 0; i < variableNumber; i++) {

        table[i] = new std::string[terminalNumber];
    }
}

int LL1::getMapElementIndex(char key)
{
    int i = 0;
    for (auto singleGrammar : grammar)
    {
        if (singleGrammar.first == key)
        {
            return i;
        }
        i++;
    }
    
    return i;
}

bool LL1::checkForLL1()
{
    for (auto theThing : first)
    {
        if(first[theThing.first].find('~') != first[theThing.first].end())
        {
            for (auto theThingThings : theThing.second)
            {
                if (follow[theThing.first].find(theThingThings) != follow[theThing.first].end())
                {
                    return false;
                }
                
            }
            
        }

    }

    return true;
}

void LL1::parser(char startingSymbol , std::string input)
{
    int lookAheadCounter = 0;
    lookAhead = input[lookAheadCounter];
    stack.push_back('$');
    stack.push_back(startingSymbol);

    while (true)
    {
        std::cout << "------------------------\n";
        char top = stack[stack.size() - 1];
        stack.pop_back();
        std::cout << "lookAhead : " << lookAhead << '\n';
        std::cout << "top : " << top << '\n';
        printStack();

        if (top == '$' && lookAhead == '$')
        {
            std::cout << "done done\n";
            return;
        }
        

        int index = returnTerminalIndex(lookAhead);

        if (top >= 'A' && top <= 'Z')
        {
            int index1 =  getMapElementIndex(top);
            std::string rule = table[index1][index];
            std::cout << "rule : " << rule << '\n';
            if (rule.size() == 0)
            {
                std::cout << "\n--{wrong input format}--\n";
                return;
            }
            
            if (rule == "~")
            {
                continue;
            }
            

            for (int i = rule.size() - 1 ; i >=0 ; i--)
            {
                stack.push_back(rule[i]);
            }
            
        }
        else if(lookAhead == top)
        {
            std::cout << "~~~~~~ found a match : " << top << " ~~~~~~\n";
            lookAheadCounter++;
            lookAhead = input[lookAheadCounter];

        }
        

    }
    
}

void LL1::setNumbers()
{
    variableNumber = grammar.size();

    stackSetGeneral.clear();

    for (auto singleGrammar : grammar)
    {
        for (int i = 0; i < singleGrammar.second.size(); i++)
        {
            for (size_t j = 0; j < singleGrammar.second[i].size(); j++)
            {
                //if (singleGrammar.second[i][j] >= 'a' && singleGrammar.second[i][j] <= 'z' && (stackSetGeneral.find(singleGrammar.second[i][j]) == stackSetGeneral.end()))
                if (isItATerminal(singleGrammar.second[i][j]) && (stackSetGeneral.find(singleGrammar.second[i][j]) == stackSetGeneral.end()))
                {
                    terminalNumber++;
                    stackSetGeneral.insert(singleGrammar.second[i][j]);
                }
                
            }
            
        }
        
    }

    terminalNumber++;
    stackSetGeneral.insert('$');

}

void LL1::makeTable()
{
    setNumbers();
    initTable();
    fillTable();
}

int LL1::returnTerminalIndex(char terminal)
{
    for (size_t i = 0; i < stackSetGeneral.size(); i++)
    {
        if (*std::next(stackSetGeneral.begin() , i) == terminal)
        {
            return i;
        }
        
    }
    return -1;
    
}

bool LL1::doesItGoesToTerminal(char left , int grammarIndex , char terminal , std::unordered_set<char>& tempSet)
{

    tempSet.insert(left);

    for (int j = 0; j < grammar[left][grammarIndex].size(); j++)
    {
        if (grammar[left][grammarIndex][j] == terminal)
        {
            tempSet.clear();
            return true;
        }
        else if (grammar[left][grammarIndex][j] >= 'A' && grammar[left][grammarIndex][j] <= 'Z')
        {
            if (tempSet.find(grammar[left][grammarIndex][j]) != tempSet.end())
            {
                if (doesItGoesToLambda(left) == true)
                {
                    continue;
                }
                else
                {
                    break;
                }
                
            }
            else
            {
                for (int i = 0; i < grammar[grammar[left][grammarIndex][j]].size(); i++)
                {
                    bool result = doesItGoesToTerminal(grammar[left][grammarIndex][j] , i , terminal , tempSet);
                    if (result == true)
                    {
                        tempSet.clear();
                        return true;
                    }
                    
                }
                
            }
            
        }
        else
        {
            return false;
        }
        
    }
        
    return false;
    
}


void LL1::fillTable()
{

    std::unordered_set<char> tempSet;

    int grammarCounterIndex = 0;
    for (auto singleGrammar : grammar)
    {

        for (int k = 0; k < first[singleGrammar.first].size(); k++)
        {
            char terminal = *std::next(first[singleGrammar.first].begin() , k);

            char left = singleGrammar.first;

            if (terminal == '~')
            {

                for (int i = 0; i < follow[left].size(); i++)
                {
                    char followTerminal =  *std::next(follow[left].begin() , i);
                    int indx = returnTerminalIndex(followTerminal);
                    
                    std::cout << "var : " << left << " and terminal(FOLLOW) : " << followTerminal << " - with rule : ~ " << '\n';
                    table[grammarCounterIndex][indx] = "~";
                }
                
                continue;
            }
            


            int index = returnTerminalIndex(terminal);

            if (index == -1)
            {
                // code
                std::cout << "yoooooooooooo";
                exit(EXIT_FAILURE);
            }

            for (int i = 0; i < grammar[singleGrammar.first].size(); i++)
            {
                tempSet.clear();
                if(doesItGoesToTerminal(singleGrammar.first , i , terminal , tempSet))
                {
                    std::cout << "var : " << singleGrammar.first << " and terminal : " << terminal << " - with rule : " << singleGrammar.second[i] << '\n';
                    table[grammarCounterIndex][index] = singleGrammar.second[i];
                }
            }
            
        }
        grammarCounterIndex++;

    }
    
}

void LL1::makeFirst()
{

    for (auto singleGrammar : grammar)
    {
        firsts(singleGrammar.first , first[singleGrammar.first]);
        if (doesItHaveLambda(singleGrammar.first))
           first[singleGrammar.first].insert('~');
        stackSetGeneral.clear();
        stackSetLamdba.clear();
    }
    
};

bool LL1::isItATerminal(char c)
{

    std::string terminals = "+-*/()i";

    for (int i = 0; i < terminals.size(); i++)
    {
        if(terminals[i] == c)
        {
            return true;
        }
    }
    
    return false;
}

void LL1::firsts(char left , std::unordered_set<char>& vec)
{
    int amountOfGrammars = grammar[left].size();

    for (size_t i = 0; i < amountOfGrammars; i++)
    {

        int counter = 0;
        int sizeOfGrammar = grammar[left][i].size();
        for (size_t j = 0; j < grammar[left][i].size(); j++)
        {

            if(isItATerminal(grammar[left][i][j]))   //if (grammar[left][i][j] >= 'a' && grammar[left][i][j] <= 'z' && counter == j)
            {
                vec.insert(grammar[left][i][j]);
                break;
            }
            else if (grammar[left][i][j] >= 'A' && grammar[left][i][j] <= 'Z')
            {
                if(stackSetGeneral.find(grammar[left][i][j]) != stackSetGeneral.end())
                {
                    if(!doesItGoesToLambda(grammar[left][i][j]))
                    {
                        stackSetLamdba.clear();
                    }
                    else
                        counter++;

                    if (counter == sizeOfGrammar)
                    {
                        vec.insert('~');
                    }
                    continue;
                }

     //           std::cout << "going inside with : " << grammar[left][i][j] << '\n';
                stackSetGeneral.insert(grammar[left][i][j]);

                firsts(grammar[left][i][j] , vec);
       //         std::cout << "out of " << grammar[left][i][j] << '\n';

                if(!doesItGoesToLambda(grammar[left][i][j]))
                {
                    stackSetLamdba.clear();
                    break;
                }
                else
                    counter++;
                
          //      std::cout << left << '\n';
                if (counter == sizeOfGrammar)
                {
                    vec.insert('~');
                }
                
            }
        
        }
    }
    

}

bool LL1::doesItHaveLambda(char left)
{
    int amountOfGrammars = grammar[left].size();
    for (int i = 0; i < amountOfGrammars; i++)
    {
        if (grammar[left][i][0] == '~')
        {
            return true;
        }
        
    }
    return false;
}

bool LL1::doesItGoesToLambda(char left)
{

    if(doesItHaveLambda(left))
        return true;
    
    int amountOfGrammars = grammar[left].size();
    for (int i = 0; i < amountOfGrammars; i++)
    {
        int counter = 0;
        for (int j = 0; j < grammar[left][i].size(); j++)
        {

            if (grammar[left][i][j] >= 'A' && grammar[left][i][j] <= 'Z' && grammar[left][i][j] != left)
            {

                if (stackSetLamdba.find(grammar[left][i][j]) != stackSetLamdba.end())
                {
                    continue;
                }
    
                stackSetLamdba.insert(grammar[left][i][j]);

                if(doesItGoesToLambda(grammar[left][i][j]))
                {
                    counter++;
                }
            }
            else
            {
                break;
            }

            if (counter == grammar[left][i].size())
            {
                return true;
            }
            

        }
         
    }

    return false;

}

void LL1::makefollow()
{
    bool starter = false;
    if (grammar.find('S') != grammar.end())
    {
        follow['S'].insert('$');
        starter = true;
    }

    // base
    for (auto all : grammar)
    {
        follows(all.first , follow[all.first]);
    }

    // replace and clean up
    for (auto all : grammar)
    {
        followCleanUp(all.first);
    }
    

};

void LL1::follows(char left , std::unordered_set<char>& vec)
{
    for (auto singleGrammar : grammar)
    {
        for (size_t i = 0; i < singleGrammar.second.size(); i++)
        {
            for (size_t j = 0; j < singleGrammar.second[i].size(); j++)
            {
                if (singleGrammar.second[i][j] == left)
                {
                    here:
                    if (singleGrammar.second[i].size() == j + 1 && singleGrammar.second[i][j] != singleGrammar.first)
                    {  
                        vec.insert(singleGrammar.first);
                    }
                    //else if(singleGrammar.second[i][j + 1] >= 'a' && singleGrammar.second[i][j + 1] <= 'z')
                    else if(isItATerminal(singleGrammar.second[i][j + 1]))
                    {
                        vec.insert(singleGrammar.second[i][j + 1]);
                    }
                    else if (singleGrammar.second[i][j + 1] >= 'A' && singleGrammar.second[i][j + 1] <= 'Z')
                    {
                        bool doesItGoesToLamdba = false;
                        for (auto thing : first[singleGrammar.second[i][j + 1]])
                        {
                            if (thing != '~')
                            {
                                vec.insert(thing);
                            }
                            else
                            {
                                doesItGoesToLamdba = true;
                            }
                            
                        }
                        if (doesItGoesToLamdba)
                        {
                            j++;
                            goto here;
                        }
                        
                    }
                }            
            }
            
        }
    }
    
};

void LL1::printSet(char left)
{
    for (auto thing : follow[left])
    {
        std::cout << thing << ',';
    }
    std::cout << '\n';
    
}

void LL1::followCleanUp(char left)
{

    std::vector<char> toRemove;

    for (int i = follow[left].size() - 1 ; i >=0 ; i--)
    {
        char thing = *std::next(follow[left].begin(), i);
        if (thing >= 'A' && thing <= 'Z' && thing != left)
        {
            int before = follow[left].size();
            follow[left].insert(follow[thing].begin() , follow[thing].end());
            int after = follow[left].size();
            i += after - before;
            toRemove.push_back(thing);
        }
        else if(thing == left)
        {
            toRemove.push_back(thing);
        }
        
    }

    for (auto removingElement : toRemove)
    {
        follow[left].erase(removingElement);
    }
    
    
}


void LL1::printGrammar()
{
    for (auto thing : grammar)
    {
        std:: cout << thing.first << "->";
        for (auto vec : thing.second)
        {
            std::cout << vec << '|';
        }
        std::cout << '\n';
    }
    
    std::cout << "\n";
}

void LL1::printFirst()  
{
    std::cout << "first() : \n";
    for (auto all : first)
    {
        std:: cout << '{' << all.first << "} : ";
        for (auto firsts : all.second)
        {
            std::cout << firsts << ',';
        }
        std::cout << '\n';    
    }
    std::cout << "\n";
    
}

void LL1::printFollow()
{
    std::cout << "follow() : \n";
    for (auto all : follow)
    {
        std:: cout << '{' << all.first << "} : ";
        for (auto firsts : all.second)
        {
            std::cout << firsts << ',';
        }
        std::cout << '\n';    
    }
    std::cout << "\n\n\n";
}

void LL1::printTable()
{
    std::cout << '\n';
    for (size_t i = 0; i < variableNumber; i++)
    {
        auto it = *std::next(grammar.begin() , i);
        std::cout << "var : " << it.first << '\n';
        for (size_t j = 0; j < terminalNumber; j++)
        {
            char terminal = *std::next(stackSetGeneral.begin() , j);
            if (table[i][j].size() <= 0)
            {
                continue;
            }
            
            std::cout << "terminal : " << terminal << " : " << table[i][j] << '\n';
        }
        std::cout << '\n';
    }
    
}

void LL1::printStack()
{
    std::cout << "stack : ";
    for (size_t i = 0; i < stack.size(); i++)
    {
        std::cout << stack[i] << '|';
    }
    std::cout << '\n';
    
}

