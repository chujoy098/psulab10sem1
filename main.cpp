#include <iostream>
#include "main.h"
int main() {
    int n;
    do{
        std::cout << "Laboratory Work 9.\n"
        "Select task number:\n"
        "1. d3\n"
        "2. d25\n"
        "3. lw12\n"
        "4. lw25\n"
        "5. lw62\n"
        "6. Exit.\nSelect number: ";
        do
        {
            std::cin>>n;
        }while(n<1||n>5);

        switch(n)
        {
            case 1:
            d3();
            break;
            case 2:
            d25();
            break;
            case 3:
            lw12();
            break;
            case 4:
            lw25();
            break;
            case 5:
            lw62();
            default:
            break;
        };
    }while(n!=5);
    return 0;
}