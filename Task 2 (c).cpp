#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;
// Function to set priority of operators
int precedence(char op) 
{
    if (op == '+' || op == '-') return 1;   // low priority
    if (op == '*' || op == '/') return 2;   // high priority
    return 0;
}
// Convert Infix Postfix
string infixToPostfix(string infix) 
{
    stack<char> st;
    string postfix = "";
    for (char ch : infix) 
	{
        if (isspace(ch)) continue; // skip spaces
        if (isdigit(ch)) 
		{
            postfix += ch; // number goes directly to postfix
        }
        else if (ch == '(') 
		{
            st.push(ch); // push opening bracket
        }
        else if (ch == ')') 
		{
            while (!st.empty() && st.top() != '(') 
			{
                postfix += st.top();
                st.pop();
            }
            st.pop(); // remove '('
        }
        else 
		{ // operator
            while (!st.empty() && precedence(st.top()) >= precedence(ch)) 
			{
                postfix += st.top();
                st.pop();
            }
            st.push(ch);
        }
    }
    // Pop any remaining operators
    while (!st.empty()) 
	{
        postfix += st.top();
        st.pop();
    }
    return postfix;
}
// Evaluate Postfix expression
int evaluatePostfix(string postfix) 
{
    stack<int> st;
    for (char ch : postfix) 
	{
        if (isdigit(ch)) 
		{
            st.push(ch - '0'); // convert char to int
        } 
		else 
		{
            int val2 = st.top(); st.pop();
            int val1 = st.top(); st.pop();
            switch (ch) 
			{
                case '+': st.push(val1 + val2); break;
                case '-': st.push(val1 - val2); break;
                case '*': st.push(val1 * val2); break;
                case '/': st.push(val1 / val2); break;
            }
        }
    }
    return st.top();
}
int main() 
{
    string infix;
    cout << "Enter arithmetic expression: ";
    getline(cin, infix);
    string postfix = infixToPostfix(infix);
    cout << "Postfix Expression: " << postfix << endl;
    int result = evaluatePostfix(postfix);
    cout << "Result: " << result << endl;
    return 0;
}

