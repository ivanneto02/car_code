#include <iostream>

void changeTheParameter(int& memoryOfIntegerValue)
{
    memoryOfIntegerValue = 10;
}

int main()
{
    int myVariable = 20;
    changeTheParameter(myVariable);
    std::cout << myVariable << std::endl;
}
