#include <stdlib.h>
#include <string.h>
#include "Nfa.h"


int main()
{
    const char* regex = "(0|1)*101(0|1)*";

    Lexer lexer;
    LexerInit(&lexer, regex);
    Node* tree = Parse(&lexer);
    if(err)
    {
        printf("%s", error);
        return -1;
    }
    NodePrintTree(tree);
    Nfa nfa;
    NfaInit(&nfa, tree);
    if(err)
    {
        printf("%s", error);
        return -1;
    }
    NfaPrint(&nfa);
    int match = NfaMatch(&nfa,"aabb");
    char input[256];
    while(1)
    {
        fgets(input, 256, stdin);
        input[strcspn(input, "\n")] = 0;
        if(!strcmp(input, "exit"))
        {
            break;
        }
        int matched = NfaMatch(&nfa, input);
        if(matched)
        {
            printf("Match\n");
        }
        else
        {
            printf("No match\n");
        }
    }
    
    NfaCleanUp(&nfa);
    NodeCleanUp(tree);

}
