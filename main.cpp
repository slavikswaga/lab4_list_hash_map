#include "list.hpp"
#include <boost/functional/hash.hpp>
#include <string>

int main(int, char**){

    //TODO MOVE ALL CHECKS TO UNIT_TESTS
    DoubleLinkedList<int> linkedlsl(12, 223);
    linkedlsl.push_front(2);
    int i = 13;
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        (*it) = 10 + (i++);
    linkedlsl.push_front(2312);
    linkedlsl.push_front(1);
    linkedlsl.push_back(32);
    linkedlsl.push_back(32);
    linkedlsl.push_back(32);
    linkedlsl.push_back(32);
    linkedlsl.pop_front();
    linkedlsl.pop_front();
    linkedlsl.pop_front();
    linkedlsl.pop_front();
    linkedlsl.pop_front();
    linkedlsl.pop_front();
    linkedlsl.pop_back();
    linkedlsl.pop_back();
    for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
        std::cout << *it << std::endl;
    std::cout << "--------------------------\n";
    // std::cout << linkedlsl.front() << std::endl;
    // std::cout << linkedlsl.back() << std::endl;
    // linkedlsl.pop_front();
    // linkedlsl.pop_back();
    // linkedlsl.pop_back();
    // std::cout << "--------------------------\n";
    // for(auto it = linkedlsl.begin(); it != linkedlsl.end(); ++it)
    //     std::cout << *it << std::endl;
    // std::cout << "--------------------------\n";
    std::cout << linkedlsl.size() << std::endl;
    std::cout << "index 0 - " << linkedlsl.getAt(0) << std::endl;
    std::cout << "index 1 - " << linkedlsl.getAt(1) << std::endl;
    std::cout << "index 2 - " << linkedlsl.getAt(2) << std::endl;
    std::cout << "index 3 - " << linkedlsl.getAt(3) << std::endl;
    std::cout << "index 4 - " << linkedlsl.getAt(4) << std::endl;
    std::cout << "index 5 - " << linkedlsl.getAt(5) << std::endl;
    std::cout << "index 6 - " << linkedlsl.getAt(6) << std::endl;
    std::cout << "index 7 - " << linkedlsl.getAt(7) << std::endl;
    std::cout << "index 8 - " << linkedlsl.getAt(8) << std::endl;
    std::cout << "index 9 - " << linkedlsl.getAt(9) << std::endl;
    std::cout << "index 10 - " << linkedlsl.getAt(10) << std::endl;

    linkedlsl.insert(5, 1191329);


    std::cout << "index 0 - " << linkedlsl.getAt(0) << std::endl;
    std::cout << "index 1 - " << linkedlsl.getAt(1) << std::endl;
    std::cout << "index 2 - " << linkedlsl.getAt(2) << std::endl;
    std::cout << "index 3 - " << linkedlsl.getAt(3) << std::endl;
    std::cout << "index 4 - " << linkedlsl.getAt(4) << std::endl;
    std::cout << "index 5 - " << linkedlsl.getAt(5) << std::endl;
    std::cout << "index 6 - " << linkedlsl.getAt(6) << std::endl;
    std::cout << "index 7 - " << linkedlsl.getAt(7) << std::endl;
    std::cout << "index 8 - " << linkedlsl.getAt(8) << std::endl;
    std::cout << "index 9 - " << linkedlsl.getAt(9) << std::endl;
    std::cout << "index 10 - " << linkedlsl.getAt(10) << std::endl;
    std::cout << "index 11 - " << linkedlsl.getAt(11) << std::endl;
    
    linkedlsl.erase(7);
    std::cout << "--------------------------\n";
    std::cout << "index 0 - " << linkedlsl.getAt(0) << std::endl;
    std::cout << "index 1 - " << linkedlsl.getAt(1) << std::endl;
    std::cout << "index 2 - " << linkedlsl.getAt(2) << std::endl;
    std::cout << "index 3 - " << linkedlsl.getAt(3) << std::endl;
    std::cout << "index 4 - " << linkedlsl.getAt(4) << std::endl;
    std::cout << "index 5 - " << linkedlsl.getAt(5) << std::endl;
    std::cout << "index 6 - " << linkedlsl.getAt(6) << std::endl;
    std::cout << "index 7 - " << linkedlsl.getAt(7) << std::endl;
    std::cout << "index 8 - " << linkedlsl.getAt(8) << std::endl;
    std::cout << "index 9 - " << linkedlsl.getAt(9) << std::endl;
    std::cout << "index 10 - " << linkedlsl.getAt(10) << std::endl;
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

    /*          hash map         */
    boost::hash<std::string> hasher;
    
    std::size_t value1 = hasher("Hello");
    std::size_t value2 = hasher("World!");

    std::cout << value1 << '\n';
    std::cout << value2 << '\n';

}