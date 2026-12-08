#include <iostream>
#include <string>
using namespace std;


const int MAX_STATES = 100;                    // the maximum number of states(size of array)

// function that builds the NFA table directly from a Regular Expression and returns the last state number
int buildNFA(string regex, char nfa[][MAX_STATES], int start_state) 
{
    int len = regex.length();

    // 1. Check if there is a '|' outside of parentheses (e.g., "a|b")
    int parens = 0;
    for (int i = 0; i < len; ++i) 
    {
        if (regex[i] == '(') parens++;
        else if (regex[i] == ')') parens--;
        else if (parens == 0 && regex[i] == '|') 
        {
            string left = regex.substr(0, i);
            string right = regex.substr(i + 1);

            int s1 = start_state + 1;
            nfa[start_state][s1] = 'E';                  // epsilon branch to left side
            int e1 = buildNFA(left, nfa, s1);

            int s2 = e1 + 1;
            nfa[start_state][s2] = 'E';                  // epsilon branch to right side
            int e2 = buildNFA(right, nfa, s2);

            int end_state = e2 + 1;
            nfa[e1][end_state] = 'E';                    // merge left side
            nfa[e2][end_state] = 'E';                    // merge right side
            return end_state;
        }
    }

    // 2. Otherwise, read the regex piece by piece from left to right
    int curr = start_state;
    for (int i = 0; i < len; ++i) 
    {
        string sub = "";

        // If we see '(', grab everything inside the matching ')'
        if (regex[i] == '(') 
        {
            int count = 1;
            int j = i + 1;
            while (j < len && count > 0) 
            {
                if (regex[j] == '(') count++;
                else if (regex[j] == ')') count--;
                j++;
            }
            sub = regex.substr(i + 1, j - i - 2);
            i = j - 1;                                 // move i to the closing ')'
        } 
        else 
        {
            sub = regex.substr(i, 1);                  // grab a single character like "a"
        }

        // 3. Check if the piece is followed by '*'
        if (i + 1 < len && regex[i + 1] == '*') 
        {
            i++;                                       // skip past the '*'
            int inner_start = curr + 1;
            int inner_end = buildNFA(sub, nfa, inner_start);
            int after = inner_end + 1;

            nfa[curr][inner_start] = 'E';                // enter loop
            nfa[curr][after] = 'E';                      // skip loop (0 times)
            nfa[inner_end][inner_start] = 'E';           // repeat loop
            nfa[inner_end][after] = 'E';                 // exit loop

            curr = after;
        } 
        else if (sub.length() == 1) 
        {
            nfa[curr][curr + 1] = sub[0];              // normal letter transition
            curr = curr + 1;
        } 
        else 
        {
            curr = buildNFA(sub, nfa, curr);           // group in parentheses without '*'
        }
    }

    return curr;
}

// Function to compute the epsilon-closure of a given state in an NFA
void ce_closure(int num_states, char nfa[][MAX_STATES], int target_state, int e_closure[])
{
     int stack[MAX_STATES];                    //the stack to perform depth search
    int top = -1;                             
    e_closure[target_state] = 1;              //marks the target state as reachable because it is reachable from itself
    stack[++top] = target_state; 

    
    while (top >= 0) 
    {
        int current_state = stack[top--];     //pops the top state from the stack to check for its epsilon transitions

        for (int i = 0; i < num_states; ++i) 
        {
            if (nfa[current_state][i] == 'E' && e_closure[i] == 0) //checks if there is a transtion from current state to i AND if there are unvisted states that have e_closure
            {     
                e_closure[i] = 1;             //marks the target is reachable
                stack[++top] = i;             //it works like a bridge or a stepping stone when it is pushed that means we checked the state
            }
        }
    }

}

// Function to draw the NFA transition diagram
void drawNFA(int num_states, char nfa[][MAX_STATES])
{
    cout << "\n========= NDFSA Transition Diagram =========\n";
    cout << "Start State : (0)\n";
    cout << "Accept State: ((" << num_states - 1 << "))\n";
    cout << "--------------------------------------------\n";

    for (int u = 0; u < num_states; ++u) 
    {
        for (int v = 0; v < num_states; ++v) 
        {
            if (nfa[u][v] != 0) 
            {
                cout << "  (" << u << ") --[ ";
                if (nfa[u][v] == 'E')
                    cout << "eps";
                else
                    cout << nfa[u][v];
                cout << " ]--> (" << v << ")\n";
            }
        }
    }
    cout << "============================================\n\n";
}

// Function to print the epsilon-closure of a given state
void out(int num_states, int target_state, int e_closure[])
{
    cout << "e-closure(" << target_state << ") = { ";    
    for (int i = 0; i < num_states; ++i) 
    {
        if (e_closure[i] == 1)                //checks if the state have Epsilon transitions, if yes then it prints it
        {      
            cout << i << " ";
        }
    }
    cout << "}\n";
}

int main() 
{
    char nfa[MAX_STATES][MAX_STATES] = {0};    //the whole map of the automaton 

    string regex;                             //the regular expression to be converted into NFA
    cout << "Enter a regular expression: ";
    cin >> regex;

    int last_state = buildNFA(regex, nfa, 0); //calls the function to build the NFA and returns the last state number
    int num_states = last_state + 1;          //the total number of states in the NFA

    drawNFA(num_states, nfa);                 //draws the NFA transition diagram
    
    while (true)
    {
        int target_state;                     //the target state to find its epsilon-closure
        cout << "Enter the state to find its epsilon-closure: ";
        cin >> target_state;

        if (target_state==-1)                 //exit the loop if the user enters -1
        {             
            cout << "Exiting the program." << endl;                  
            break;
        }
        int e_closure[MAX_STATES] = {0};      //an array to store the epsilon-closure of the target state
   
        ce_closure(num_states, nfa, target_state, e_closure); //calls the function to find the epsilon-closure of the target state

        //prints the e_closure
        out(num_states, target_state, e_closure);
    }

    return 0;
}
