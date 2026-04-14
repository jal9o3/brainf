#include <iostream>
#include <fstream>
using namespace std;

int find_matching_bracket_forward(int pc, string source_code)
{
    pc++; // Move to the next instruction
    for (int depth = 1; depth > 0; pc++)
    {
        if (source_code[pc] == '[')
            depth++;
        if (source_code[pc] == ']')
            depth--;
    }

    return pc++;
}

int find_matching_bracket_backward(int pc, string source_code)
{
    // Move to the previous instruction
    pc--;
    for (int depth = 1; depth > 0; pc--)
    {
        if (source_code[pc] == ']')
            depth++;
        if (source_code[pc] == '[')
            depth--;
    }

    return pc++;
}

void interpret_brainfuck(string source_code)
{
    // Initialization
    int tape[30000];
    int pointer = 0;
    int pc = 0;

    // Main execution loop
    while (pc < source_code.length())
    {
        char command = source_code[pc];

        if (command == '>')
        {
            pointer++;
        }
        else if (command == '<')
        {
            pointer--;
        }
        else if (command == '+')
        {
            tape[pointer]++;
        }
        else if (command == '-')
        {
            tape[pointer]--;
        }
        else if (command == '.')
        {
            cout << (char) tape[pointer] << flush;
        }
        else if (command == ',')
        {
            tape[pointer] = getchar();
        }
        else if (command == '[')
        {
            if (tape[pointer] == 0)
            {
                // Jump forward to the instruction AFTER the matching ']'
                pc = find_matching_bracket_forward(pc, source_code);
            }
        }
        else if (command == ']')
        {
            if (tape[pointer] != 0)
            {
                // Jump back to the matching '['
                pc = find_matching_bracket_backward(pc, source_code);
            }
        }
        pc++;
    }
}

int main(int argc, char *argv[])
{
    // Enter REPL if no file specified
    if (argc == 1)
    {
        string source_line;
        while (1)
        {
            cout << "> ";
            cin >> source_line;
            interpret_brainfuck(source_line);
        }
    }
    else
    {
        // Read file specified in command line
        string source_line, source_code;
        ifstream SourceFile(argv[1]);
        while (getline(SourceFile, source_line))
        {
            source_code.append(source_line);
        }
        interpret_brainfuck(source_code);

        return 0;
    }
}