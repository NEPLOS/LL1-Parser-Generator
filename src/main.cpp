
#include <iostream>

#include "../lib/LL1.h"

int main(int argc, char *argv[])
{

    LL1 test;

    // test.grammar['A'].push_back("BAa");
    // test.grammar['A'].push_back("~");
    // test.grammar['B'].push_back("bBc");
    // test.grammar['B'].push_back("AA");

    // test.grammar['X'].push_back("cS");
    // test.grammar['X'].push_back("~");
    // test.grammar['Y'].push_back("dS");
    // test.grammar['Y'].push_back("~");
    // test.grammar['Z'].push_back("eS");
    // test.grammar['A'].push_back("XYZ");
    // test.grammar['A'].push_back("~");
    // test.grammar['S'].push_back("aS");
    // test.grammar['S'].push_back("Ab");

    // test.grammar['S'].push_back("XY");
    // test.grammar['S'].push_back("Aa");
    // test.grammar['X'].push_back("bY");
    // test.grammar['X'].push_back("a");
    // test.grammar['X'].push_back("~");
    // test.grammar['Y'].push_back("c");
    // test.grammar['A'].push_back("b");


    // test.grammar['X'].push_back("Yw");
    // test.grammar['X'].push_back("zX");
    // test.grammar['X'].push_back("~");
    // test.grammar['Y'].push_back("vX");
    // test.grammar['S'].push_back("XYX");

    // test.grammar['C'].push_back("h");
    // test.grammar['C'].push_back("~");
    // test.grammar['B'].push_back("g");
    // test.grammar['B'].push_back("~");
    // test.grammar['A'].push_back("BC");
    // test.grammar['A'].push_back("da");
    // test.grammar['S'].push_back("ACB");
    // test.grammar['S'].push_back("Cbb");
    // test.grammar['S'].push_back("Ba");

    // test.grammar['S'].push_back("aA");
    // test.grammar['S'].push_back("bB");
    // test.grammar['S'].push_back("BC");
    // test.grammar['S'].push_back("d");
    // test.grammar['C'].push_back("cC");
    // test.grammar['C'].push_back("~");
    // test.grammar['B'].push_back("bA");
    // test.grammar['B'].push_back("aB");
    // test.grammar['B'].push_back("~");
    // test.grammar['A'].push_back("CB");
    // test.grammar['A'].push_back("CaB");

    // test.grammar['A'].push_back("Sc");
    // test.grammar['A'].push_back("~");
    // test.grammar['S'].push_back("Aa");
    // test.grammar['S'].push_back("Sb");

    
    test.grammar['S'].push_back("TZ");
    test.grammar['Z'].push_back("+TZ");
    test.grammar['Z'].push_back("~");
    test.grammar['T'].push_back("FY");
    test.grammar['Y'].push_back("*FY");
    test.grammar['Y'].push_back("~");
    test.grammar['F'].push_back("(S)");
    test.grammar['F'].push_back("i");
    


    test.checkLL1();

    test.parser('S' , "i+i*(i+i)$");
    
    return 0;
}
