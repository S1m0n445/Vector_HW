#include <iostream>
#include "Vector_1.h"
#include "Vector_2.h"
#include "Vector.h"
#include <algorithm>


bool compare(double a, double b)
    {
        return a > b;
    }

int main(){
    std::cout << "=============== Vector_v1 tests ===============" << std::endl;
    Vector1 e;
    std::cout << e.size() << "\n";
    Vector1 a(3, 6.7);
    std::cout << a.size() << " " << &a.get(0) << "\n";
    std::cout << a.get(1) << "\n";
    Vector1 b(5);
    for (std::size_t i = 0; i < b.size(); ++i) {
        b.set(i, i);
    }
    std::cout << b.size() << " ";
    for (std::size_t i = 0; i < b.size(); ++i) {
        std::cout << b.get(i) << " ";
    }
    std::cout << "\n";
    std::cout << "===============================================" << std::endl;

    std::cout << "=============== Vector_v2 tests ===============" << std::endl;
    Vector2 c{1.0, 2.5, 3.5, 4.5};
    std::cout << "init_list " << c.size() << " ";
    for (std::size_t i = 0; i < c.size(); ++i) {
        std::cout << c[i] << " ";
    }
    std::cout << "\n";
    Vector2 d = c;
    d[0] = 100.0;
    std::cout << "copy " << c[0] << " " << d[0] << "\n";
    Vector2 e3;
    e3 = c;
    e3[1] = 200.0;
    std::cout << "assign " << c[1] << " " << e3[1] << "\n";
    e3 = e3;
    std::cout << "self_assign " << e3.size() << " " << e3[0] << "\n";
    Vector2 f = Vector2{10.0, 20.0, 30.0};
    std::cout << "move_ctor " << f.size() << " " << f[0] << "\n";
    Vector2 g;
    g = Vector2{40.0, 50.0, 60.0};
    std::cout << "move_assign " << g.size() << " " << g[0] << "\n";
    const Vector2& cref = c;
    std::cout << "const " << cref.at(0) << " " << cref[1] << "\n";
    Vector2 n{2.0, 5.6, 2.7, 1.0};
    std::sort(n.begin(), n.end());
    for (int i = 0; i < n.size(); ++i)
    {
        std::cout << n[i] << " ";
    }
    std::cout << "\n";
    std::sort(n.begin(), n.end(), [](double a, double b){return a > b;});
    for (int i = 0; i < n.size(); ++i)
    {
        std::cout << n[i] << " ";
    }
    std::cout << "\n";
    std::cout << "===============================================" << std::endl;
    
    std::cout << "=============== Vector tests ===============" << std::endl;

    Vector fst(3, 6.7);
    Vector snd(fst);
    fst.print();
    std::cout << &fst[0] << "\n";
    snd.print();
    std::cout << &snd[0] << "\n";

    Vector<int> e4;
    e4.print();
    std::cout << "e4 size = " << e4.size() << " " << "e4 capacity = " << e4.capacity() << "\n";
    std::cout << e4.empty() << "\n";
    std::cout << (e4.empty() ? "empty" : "not empty");
    std::cout << "\n";
    Vector<double> ed(3);
    ed.print();
    ed.resize(5, 6.7);
    ed.print();
    ed.push_back(2);
    ed.push_back(10);
    ed.print();
    ed.pop_back();
    ed.print();
    Vector<double> ind{6.7, 4.0, 10.0};
    ind.print();
    ind[0] = 7.6;
    ind.at(1) = 6.7;
    ind.print();
    //std::cout << ind.at(10) << "\n";
    Vector<double> ft{1.2, 3.4, 5.6};
    Vector<double> sd{1, 2, 3, 4, 5};
    std::cout << " First: ";
    ft.print();
    std::cout << "Second: ";
    sd.print();
    ft.swap(sd);
    std::cout << " First: ";
    ft.print();
    std::cout << "Second: ";
    sd.print();

    std::cout << "===============================================" << std::endl;
    
    return 0;
}