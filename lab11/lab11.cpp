#include <iostream>
#include "one_way.h"
#include "deq.h"

float pviot;
int lg, hg; 

int main(){
    std::ifstream ifstr("ch.txt");
    /*
    std::cout << "FList\n";
    ChOne charr;
    ifstr >> charr;
    char m = charr.max();
    if (('A' <= m && m <= 'Z') || ('a' <= m && m <= 'z')){
        charr.remove_if([](char a){return ( 33 <= a && a <= 47) || (58 <= a && a <= 64); });
    }
    std::cout << charr;
    ifstr.close(); ifstr.open("int.txt");
    std::cout << "\n SList int\n";
    IntOne intarr;
    ifstr >> intarr;
    std::cout << intarr;
    if(intarr.find_if([](int a) {return a % 2 == 0;}))
        intarr.remove_if([](int a) {return a > 0;});
    std::cout << intarr;
    //*/
    /*
    ifstr.close(); ifstr.open("fl.txt");
    std::cout << "\nFDeq\n";
    FlDeq fldeq, bzdeq, ozdeq;
    ifstr >> fldeq;
    std::cout << fldeq;
    std::cout << "\nSort point: "; std::cin >> pviot;
    fldeq.split(ozdeq, bzdeq, [](float a){return a > pviot;});
    std::cout << ozdeq << " s " << bzdeq;
    ifstr.close(); ifstr.open("ch.txt");
    std::cout << "\nSDeq\n";
    ChDeq chdeq, rus, other;
    ifstr >> chdeq;
    chdeq.split(rus, other, [](char u) {return (u >= 0xC0 && u <= 0xFF);});
    std::cout << rus << "\t\t\t" << other;
    //*/
    ChDeq ch;
    ifstr >> ch;
    std::cout << ch << '\n';
    ch.sort_up();
    std::cout << ch;
    ifstr.close();
    return 0;
}