
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

void loadFile(){
    char delimiter = ',';
    std::vector<std::vector<std::string>> csvRows;

    ifstream input_file("TiledTest.csv");
    if (!input_file.is_open()) {
        printf("Error al abrir\n");
    }else{
        printf("Cargado...\n");
    }

    string record;
    while (std::getline(input_file, record)) {
        istringstream line(record);
        std::vector<std::string> row;
        while (std::getline(line, record, delimiter)) {
            row.push_back(record);
        }
        csvRows.push_back(row);
    }

    //cout <<"size line: " << csvRows.size() << endl;
}