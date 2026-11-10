#include <iostream>
using namespace std;


const int MAX_STATES = 20;

int main() {
    int num_states;
    int num_transitions;
    
    int nfa[MAX_STATES][MAX_STATES] = {0}; 

    cout << "Enter number of states: ";
    cin >> num_states;

    cout << "Enter number of epsilon transitions: ";
    cin >> num_transitions;

    cout << "Enter the transitions (from_state to_state) - states from 0 to " << num_states - 1 << ":\n";
    for (int i = 0; i < num_transitions; ++i) {
        int u, v;
        cin >> u >> v;
        nfa[u][v] = 1; 
    }

    int target_state;
    cout << "Enter the state to find its epsilon-closure: ";
    cin >> target_state;

    int e_closure[MAX_STATES] = {0}; 
    
    int stack[MAX_STATES]; 
    int top = -1;

    e_closure[target_state] = 1;
    stack[++top] = target_state; 

    
    while (top >= 0) {
        int current_state = stack[top--]; 

        for (int i = 0; i < num_states; ++i) {
            if (nfa[current_state][i] == 1 && e_closure[i] == 0) {
                e_closure[i] = 1; 
                stack[++top] = i; 
            }
        }
    }

   
    cout << "e-closure(" << target_state << ") = { ";
    for (int i = 0; i < num_states; ++i) {
        if (e_closure[i] == 1) {
            cout << i << " ";
        }
    }
    cout << "}\n";

    return 0;
}