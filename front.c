/**
 * This the example lexical analyzer code in pages 173 - 177 of the
 * textbook,
 *
 * Sebesta, R. W. (2012). Concepts of Programming Languages.
 * Pearson, 10th edition.
 *
 */

 /* front.c - a lexical analyzer system for simple arithmetic expressions */
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/* Global declarations */
/* Variables */
int charClass;
char lexeme[100];
char nextChar;
int lexLen;
int nextToken;
FILE* in_fp;

/* Function declarations */
void addChar();
void getChar();
void getNonBlank();
int lex();

/* Character classes */
#define LETTER 0
#define DIGIT 1
#define BLANK 2
#define UNKNOWN 99

/* Token codes */
#define INT_LIT 10
#define IDENT 11

#define AMPERSAND 18
#define PIPE 19
#define OP_MULTIPLY 20
#define OP_DIVIDE 21
#define OP_MOD 22
#define OP_ADD 23
#define OP_SUB 24
#define OP_LESS 25
#define OP_LESSEQUAL 26
#define OP_GREATER 27
#define OP_GREATEREQUAL 28
#define OP_EQUAL 29
#define OP_NOTEQUAL 30
#define OP_NOT 31
#define OP_ASSIGN 32
#define OP_AND 33
#define OP_OR 34

#define LEFT_PAREN 40
#define RIGHT_PAREN 41
#define LEFT_BRACE 42
#define RIGHT_BRACE 43
#define SEMICOLON 44
#define COMMA 45
#define FOR_CODE 50
#define IF_CODE 51
#define ELSE_CODE 52
#define WHILE_CODE 53
#define DO_CODE 54
#define SWITCH_CODE 55
#define INT_CODE 56
#define FLOAT_CODE 57
#define PRINT_CODE 58


/******************************************************/
/* main driver */
int main()
{
    /* Open the input data file and process its contents */
    if ((in_fp = fopen("front.in", "r")) == NULL) {
        printf("ERROR - cannot open front.in \n");
    }
    else {
        getChar();
        do {
            lex();
        } while (nextToken != EOF);
    }

    return 0;
}

/*****************************************************/
/* lookup - a function to lookup operators and parentheses and return the
 * token */
int lookup(char ch) {
    switch (ch) {
    case '(':
        addChar();
        nextToken = LEFT_PAREN;
        break;
    case ')':
        addChar();
        nextToken = RIGHT_PAREN;
        break;
    case '+':
        addChar();
        nextToken = OP_ADD;
        break;
    case '-':
        addChar();
        nextToken = OP_SUB;
        break;
    case '*':
        addChar();
        nextToken = OP_MULTIPLY;
        break;
    case '/':
        addChar();
        nextToken = OP_DIVIDE;
        break;
    case '%':
        addChar();
        nextToken = OP_MOD;
        break;
    case '<':
        addChar();
        nextToken = OP_LESS;
        break;
    case '>':
        addChar();
        nextToken = OP_GREATER;
        break;
    case '!':
        addChar();
        nextToken = OP_NOT;
        break;
    case '&':
        addChar();
        nextToken = AMPERSAND;
        break;
    case '|':
        addChar();
        nextToken = PIPE;
        break;
    case '{':
        addChar();
        nextToken = LEFT_BRACE;
        break;
    case '}':
        addChar();
        nextToken = RIGHT_BRACE;
        break;
    case ';':
        addChar();
        nextToken = SEMICOLON;
        break;
    case ',':
        addChar();
        nextToken = COMMA;
        break;
    case '=':
        addChar();
        nextToken = OP_ASSIGN;
        break;


    default:
        addChar();
        nextToken = EOF;
        break;
    }
    return nextToken;
}

/*****************************************************/
/* addChar - a function to add nextChar to lexeme */
void addChar() {
    if (lexLen <= 98) {
        lexeme[lexLen++] = nextChar;
        lexeme[lexLen] = 0;
    }
    else {
        printf("Error - lexeme is too long \n");
    }
}

/*****************************************************/
/* getChar - a function to get the next character of input and determine its
 * character class */
void getChar() {
    if ((nextChar = getc(in_fp)) != EOF) {
        if (isalpha(nextChar))
            charClass = LETTER;
        else if (isdigit(nextChar))
            charClass = DIGIT;
        else if (isspace(nextChar))
            charClass = BLANK;
        else charClass = UNKNOWN;
    }
    else {
        charClass = EOF;
    }
}

/*****************************************************/
/* getNonBlank - a function to call getChar until it returns a non-whitespace
 * character */
void getNonBlank() {
    while (isspace(nextChar)) getChar();
}

/*****************************************************/
/* lex - a simple lexical analyzer for arithmetic expressions */
int lex() {
    lexLen = 0;
    getNonBlank();

    switch (charClass) {
        /* Parse identifiers */
    case LETTER:
        addChar();
        getChar();
        while (charClass == LETTER || charClass == DIGIT) {
            addChar();
            getChar();
        }
        if (strcmp(lexeme, "for") == 0)
            nextToken = FOR_CODE;
        else if (strcmp(lexeme, "if") == 0)
            nextToken = IF_CODE;
        else if (strcmp(lexeme, "else") == 0)
            nextToken = ELSE_CODE;
        else if (strcmp(lexeme, "while") == 0)
            nextToken = WHILE_CODE;
        else if (strcmp(lexeme, "do") == 0)
            nextToken = DO_CODE;
        else if (strcmp(lexeme, "switch") == 0)
            nextToken = SWITCH_CODE;
        else if (strcmp(lexeme, "int") == 0)
            nextToken = INT_CODE;
        else if (strcmp(lexeme, "float") == 0)
            nextToken = FLOAT_CODE;
        else if (strcmp(lexeme, "printf") == 0)
            nextToken = PRINT_CODE;
        else
            nextToken = IDENT;
        break;

        /* Parse integer literals */
    case DIGIT:
        addChar();
        getChar();
        while (charClass == DIGIT) {
            addChar();
            getChar();
        }
        if (charClass == LETTER) {
            while ((charClass == LETTER) || (charClass == DIGIT)) {
                addChar();
                getChar();
            }
            printf("ERROR: Invalid token beginning with a digit: %s. Parsing terminated.", lexeme);
            exit(-1);
        }
        else
            nextToken = INT_LIT;
        break;

        /* Parentheses and operators */
    case UNKNOWN:
        while (charClass == UNKNOWN) {
            lookup(nextChar);
            getChar();
            if ((nextToken == LEFT_PAREN) || (nextToken == RIGHT_PAREN) || (nextToken == LEFT_BRACE || (nextToken == SEMICOLON) || (nextToken == COMMA)) || (nextToken == EOF))
                break;
        }
        if (lexLen == 2) {
            if (strcmp(lexeme, "<=") == 0)
                nextToken = OP_LESSEQUAL;
            else if (strcmp(lexeme, ">=") == 0)
                nextToken = OP_GREATEREQUAL;
            else if (strcmp(lexeme, "==") == 0)
                nextToken = OP_EQUAL;
            else if (strcmp(lexeme, "!=") == 0)
                nextToken = OP_GREATEREQUAL;
            else if (strcmp(lexeme, "&&") == 0)
                nextToken = OP_AND;
            else if (strcmp(lexeme, "||") == 0)
                nextToken = OP_OR;
        }
        else if (lexLen == 1) {
            if ((nextToken == AMPERSAND) || (nextToken == PIPE)) {
                printf("ERROR: invalid operator %s. Parsing terminated", lexeme);
                exit(-1);
            }
            else if (nextToken == EOF) {
                printf("ERROR: invalid character %s. Parsing terminated", lexeme);
                exit(-1);
            }
        }
        else {
            printf("ERROR: invalid operator %s. Parsing terminated", lexeme);
            exit(-1);
        }
        break;

        /* EOF */
    case EOF:
        nextToken = EOF;
        lexeme[0] = 'E';
        lexeme[1] = 'O';
        lexeme[2] = 'F';
        lexeme[3] = 0;
        break;
    } /* End of switch */

    printf("Next token is: %d, Next lexeme is %s\n", nextToken, lexeme);
    return nextToken;
} /* End of function lex */

