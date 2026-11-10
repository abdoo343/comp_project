#include <iostream>
using namespace std;


const int MAX_STATES = 20;                    // the maximum number of states(size of array)

int main() 
{
    int num_states;                           //the number of states(chosen by the user)
    int num_transitions;                      //the number of Epsilon transitions between states
    int nfa[MAX_STATES][MAX_STATES] = {0};    //the whole map of the automaton 
   

    // User input for number of states and transitions
    cout << "Enter number of states: ";  
    cin >> num_states;          

    cout << "Enter number of epsilon transitions: ";
    cin >> num_transitions;

    // User input for epsilon transitions  from one state to another
    cout << "Enter the epsilon transitions (from_state to_state) - states from 0 to " << num_states - 1 << ":\n";
    for (int i = 0; i < num_transitions; ++i) //loop to get the transitions from the user and store them in the nfa array
    {    
        int u, v;                             //the loop variables to check for transitions between states     
        cin >> u >> v;
        nfa[u][v] = 1; 
    }

    // User input for the target state to find its epsilon-closure
    cout << "Enter the state to find its epsilon-closure: ";
    int target_state;                         //the target state to find its epsilon-closure
    cin >> target_state;

   
    int e_closure[MAX_STATES] = {0};          //an array to store the epsilon-closure of the target state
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

    //prints the e_closure
    cout << "e-closure(" << target_state << ") = { ";    
    for (int i = 0; i < num_states; ++i) 
    {
        if (e_closure[i] == 1)                //checks if the state have Epsilon transitions, if yes then it prints it
        {      
            cout << i << " ";
        }
    }
    cout << "}\n";

    return 0;
}