#include "header.h"
int main(int argc, char* argv[]){
    if (argc > 7) {std::cout<<"Некорректные аргументы";
        return 1;
    }
    if (argv[1][0] != '-' or argv[1][1] != 't' or argv[1][2] != '\0' or argv[2][1] != '\0') {
        std::cout<<"Некорректные аргументы";
        return 1;
    }
    if (argv[2][0] != '1' and argv[2][0] != '2' and argv[2][0] != '3' and argv[2][0] != '4') {
        std::cout<<"Некорректные аргументы";
        return 1;
    }
    int listtype = std::stoi(argv[2]);
    if (argv[3][0] != '-' or argv[3][1] != 'c' or argv[3][2] != '\0') {
        std::cout<<"Некорректные аргументы";
        return 1;
    }
    int len = std::stoi(argv[4]);
    if (argv[5][0] != '-' or argv[5][1] != 'e' or argv[5][2] != '\0') {
        std::cout<<"Некорректные аргументы";
        return 1;
    }
    std::vector <int> elements = Parsed_El(argv[6]);
    if (len!=elements.size()) {
        std::cout << "Количество элементов в последнем параметре не соответствует размеру списка"<<'\n';
        return 1;
    }

    List list = {nullptr,nullptr,len,listtype};
    for (int i = 0; i < len; i++) {
        add_elem(list,elements[i]);
    }

    int n;
    std::cout<<"Номер желаемой программы: "<<'\n';
    std::cout<<"1 - Добавить элемент в конец списка"<<'\n';
    std::cout<<"2 - Печать списка"<<'\n';
    std::cout<<"3 - Поиск элемента"<<'\n';
    std::cout<<"4 - Удалить первое вхождение"<<'\n';
    std::cout<<"5 - Удалить все вхождения"<<'\n';
    std::cout<<"6 - Очистить список"<<'\n';
    std::cout<<"7 - Записать в файл"<<'\n';
    std::cout<<"8 - Считать с файла"<<'\n';
    std::cout<<"0 - Завершить программу"<<'\n';
    do {
        std::cout<<"Номер программы: ";
        std::cin >> n;
        switch (n) {
            case 1:{
                int data;
                std::cout << "Добавляемый элемент: ";
                std::cin >> data;
                add_elem(list,data);
                std::cout << '\n';
            }break;
            case 2:{
                print(list);
                std::cout << '\n';
            }break;
            case 3: {
                int data;
                std::cout << "Искомый элемент: ";
                std::cin >> data;
                std::vector<int> pos = find_el(list,data);
                if (!pos.empty()){
                    for (auto n: pos){std::cout <<' ' << n;}
                }
                else{std::cout << "Элемент не найден";};
                std::cout << '\n';
            }break;
            case 4: {
                int data;
                std::cout << "Удаляемый элемент: ";
                std::cin >> data;
                remove_el(list,data);
                std::cout << '\n';
            }break;
            case 5: {
                int data;
                std::cout << "Удаляемый элемент: ";
                std::cin >> data;
                while (!find_el(list,data).empty()) {
                    remove_el(list,data);
                 }
                std::cout << '\n';
            }break;
            case 6: {
                clear(list);
                std::cout << '\n';
            }break;
            case 7: {
                std::string filename;
                std::getline(std::cin, filename);
                std::cout << "Введи имя файла: ";
                std::getline(std::cin, filename);
                writeToFile(list,filename);
                std::cout << '\n';
            }break;
            case 8: {
                std::string filename;
                std::getline(std::cin, filename);
                std::cout << "Введи имя файла: ";
                std::getline(std::cin, filename);
                readFromFile(list,filename);
                std::cout << '\n';
            }break;
        }
    }while (n!=0);
};
