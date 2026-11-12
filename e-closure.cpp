#include <iostream>
using namespace std;


const int MAX_STATES = 20;                    // the maximum number of states(size of array)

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