#include <iostream>
#include <string.h>
using namespace std;


const int MAX_STATES = 20;                    // the maximum number of states(size of array)

// function that builds the NFA table directly from a Regular Expression and returns the last state number
int buildNFA(string regex, int nfa[][MAX_STATES], int start_state) 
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
            nfa[start_state][s1] = 1;                  // epsilon branch to left side
            int e1 = buildNFA(left, nfa, s1);

            int s2 = e1 + 1;
            nfa[start_state][s2] = 1;                  // epsilon branch to right side
            int e2 = buildNFA(right, nfa, s2);

            int end_state = e2 + 1;
            nfa[e1][end_state] = 1;                    // merge left side
            nfa[e2][end_state] = 1;                    // merge right side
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

            nfa[curr][inner_start] = 1;                // enter loop
            nfa[curr][after] = 1;                      // skip loop (0 times)
            nfa[inner_end][inner_start] = 1;           // repeat loop
            nfa[inner_end][after] = 1;                 // exit loop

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
void ce_closure(int num_states, int nfa[][MAX_STATES], int target_state, int e_closure[])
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
            if (nfa[current_state][i] == 1 && e_closure[i] == 0) //checks if there is a transtion from current state to i AND if there are unvisted states that have e_closure
            {     
                e_closure[i] = 1;             //marks the target is reachable
                stack[++top] = i;             //it works like a bridge or a stepping stone when it is pushed that means we checked the state
            }
        }
    }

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
    int num_states;                           //the number of states(chosen by the user)
    cout << "Enter number of states: ";  
    cin >> num_states;          


    int num_transitions;                      //the number of Epsilon transitions between states
    cout << "Enter number of epsilon transitions: ";
    cin >> num_transitions;


    int nfa[MAX_STATES][MAX_STATES] = {0};    //the whole map of the automaton 
    cout << "Enter the epsilon transitions (from_state to_state) - states from 0 to " << num_states - 1 << ":\n";
    for (int i = 0; i < num_transitions; ++i) //loop to get the transitions from the user and store them in the nfa array
    {    
        int u, v;                             //the loop variables to check for transitions between states     
        cin >> u >> v;
        nfa[u][v] = 1; 
    }

    
    int target_state;                         //the target state to find its epsilon-closure
    cout << "Enter the state to find its epsilon-closure: ";
    cin >> target_state;

   
    int e_closure[MAX_STATES] = {0};          //an array to store the epsilon-closure of the target state
   
    ce_closure(num_states, nfa, target_state, e_closure); //calls the function to find the epsilon-closure of the target state

    //prints the e_closure
    out(num_states, target_state, e_closure);

    return 0;
}