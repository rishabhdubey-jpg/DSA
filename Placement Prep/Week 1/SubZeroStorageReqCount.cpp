// Sub-Zero Storage Requirement Count
// Company: Standard Chartered

// Difficulty: easy

// Problem Statement
// A refrigerated warehouse operates a row of storage units, one unit per incoming order. Every order arrives with the exact holding temperature its goods require, and the shift supervisor is preparing the sub-zero handling roster. Only the orders whose required holding temperature is strictly below 0 degrees need the freezer protocol; anything at 0 degrees or warmer is handled by the ordinary chilled units. Given the required holding temperature of every order, report how many orders need the freezer protocol. Input The first line of the input consists of an integer numOfProducts , representing the number of orders ( N ). The second line consists of N space-separated integers temperature[0] , temperature[1] , ..., temperature[N-1] , representing the temperature at which each order must be held in its storage unit. When N is 0 the second line is empty or absent. Output Print a single integer: the number of orders whose required holding temperature is strictly below zero. Constraints 0 &lt; numOfProducts &lt;= 1000 -1000 &lt;= temperature[i] &lt;= 1000 More Standard Chartered OA questionsInterview experiences

// Header Files
#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
 * "temperature" representing the temperatures at which the products
 * must be preserved in the storage units.
 */
int productsAtNegativeTemp(vector<int> temperature)
{
    int answer = 0;
    // Write your code here
    for (int temp : temperature)
    {
        if (temp < 0)
        {
            answer++;
        }
    }
    return answer;
}

int main()
{

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // input for temperature
    int temperature_size = 0;
    cin >> temperature_size;

    vector<int> temperature;
    temperature.reserve(static_cast<size_t>(temperature_size));
    for (int i = 0; i < temperature_size; ++i)
    {
        int value = 0;
        cin >> value;
        temperature.push_back(value);
    }

    int result = productsAtNegativeTemp(temperature);
    cout << result << "\n";

    return 0;
}