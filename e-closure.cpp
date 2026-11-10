#include <iostream>
using namespace std;


const int MAX_STATES = 20;       // the maximum number of states(size of array)

int main() {
    int num_states;             //the number of states(chosen by the user)
    int num_transitions;        //the number of tanstions between states
    
    int nfa[MAX_STATES][MAX_STATES] = {0};   //the whole map of the automaton

    cout << "Enter number of states: ";  
    cin >> num_states;          

    cout << "Enter number of epsilon transitions: ";
    cin >> num_transitions;

    cout << "Enter the transitions (from_state to_state) - states from 0 to " << num_states - 1 << ":\n";
    for (int i = 0; i < num_transitions; ++i) {         //checks for transtion e.g nfa[3][4] means there is a transttion from state 3 to state 4
        int u, v;
        cin >> u >> v;
        nfa[u][v] = 1; 
    }

    int target_state;                     //the target or final answer we want to find the e_closure for
    cout << "Enter the state to find its epsilon-closure: ";
    cin >> target_state;

    int e_closure[MAX_STATES] = {0};     //an array to check if we reached the final answer or not
    
    int stack[MAX_STATES];              //the stack to perform depth search
    int top = -1;

    e_closure[target_state] = 1;        //checks if the final answer or target state is reachable
    stack[++top] = target_state; 

    
    while (top >= 0) {
        int current_state = stack[top--]; //could have a problem for multiple definations?

        for (int i = 0; i < num_states; ++i) {
            if (nfa[current_state][i] == 1 && e_closure[i] == 0) {     //checks if there is a transtion from current state to i AND if there are unvisted states that have e_closure
                e_closure[i] = 1;        //means the target is reachable
                stack[++top] = i;        //i works like a bridge or a stepping stone when it is pushed that means we checked the state
            }
        }
    }

   
    cout << "e-closure(" << target_state << ") = { ";    //prints the e_closure
    for (int i = 0; i < num_states; ++i) {
        if (e_closure[i] == 1) {      //checks if the state is reachable, if yes then it prints it
            cout << i << " ";
        }
    }
    cout << "}\n";

    return 0;
}