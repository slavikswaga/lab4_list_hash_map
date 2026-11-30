#include "list.hpp"

int main(int, char**){

    DoubleLinkedList<int> linkedlsl(8);
    int i = 13;
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        (*it) = 10 + (i++);
    linkedlsl.push_front(2312);
    linkedlsl.push_back(6417);
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << linkedlsl.front() << std::endl;
    std::cout << linkedlsl.back() << std::endl;
    linkedlsl.pop_front();
    linkedlsl.pop_back();
    linkedlsl.pop_back();
    std::cout << "--------------------------\n";
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    std::cout << "index 0 - " << linkedlsl.getAt(0) << std::endl;
    std::cout << "index 1 - " << linkedlsl.getAt(1) << std::endl;
    std::cout << "index 2 - " << linkedlsl.getAt(2) << std::endl;
    std::cout << "index 3 - " << linkedlsl.getAt(3) << std::endl;
    std::cout << "index 4 - " << linkedlsl.getAt(4) << std::endl;
    std::cout << "index 5 - " << linkedlsl.getAt(5) << std::endl;
    std::cout << "index 6 - " << linkedlsl.getAt(6) << std::endl;

    linkedlsl.insert(5, 1199);
    linkedlsl.insert(6, 666);
    

    //std::cout << linkedlsl.size() << std::endl;
    std::cout << "--------------------------\n";
    std::cout << "--------------------------\n";
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    linkedlsl.erase(0);
    std::cout << "--------------------------\n";
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    linkedlsl.erase(7);
    std::cout << "--------------------------\n";
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    linkedlsl.erase(3);
    std::cout << "--------------------------\n";
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    /*std::sort(linkedlsl.begin(), linkedlsl.end());
    std::cout << "--------------------------\n";
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";*/
    DoubleLinkedList<int> ads(10);
    std::swap(ads, linkedlsl);
    for(auto it = ads.cbegin(); it != ads.cend(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    std::reverse(ads.begin(), ads.end());
    for(auto it = ads.cbegin(); it != ads.cend(); it++)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    auto it = ads.begin();
    std::advance(it, 3);
    std::cout << *it << std::endl;
    std::advance(it, -2);
    std::cout << *it << std::endl;
    std::cout << std::distance(ads.begin(), ads.end()) << std::endl;
    ads[3];
    linkedlsl.clear();
    std::cout << linkedlsl.size() << std::endl;
}