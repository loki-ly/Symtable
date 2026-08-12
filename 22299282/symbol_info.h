#ifndef SYMBOL_INFO_H
#define SYMBOL_INFO_H

#include <bits/stdc++.h>
using namespace std;

class symbol_info {
private:
    string name;
    string type;
    string symbol_type;
    string data_type;
    vector<string> parameters;
    int array_size;
    bool is_array;
    bool is_function;

public:
    symbol_info(string name = "", string type = "") {
        this->name = name;
        this->type = type;
        this->symbol_type = "";
        this->data_type = "";
        this->array_size = 0;
        this->is_array = false;
        this->is_function = false;
    }

    string get_name() const { return name; }
    string get_type() const { return type; }
    string getname() const { return name; }
    string gettype() const { return type; }

    void set_name(string name) { this->name = name; }
    void set_type(string type) { this->type = type; }
    void setname(string name) { this->name = name; }
    void settype(string type) { this->type = type; }

    string get_symbol_type() const { return symbol_type; }
    string get_data_type() const { return data_type; }
    vector<string> get_parameters() const { return parameters; }
    int get_array_size() const { return array_size; }
    bool is_array_symbol() const { return is_array; }
    bool is_function_symbol() const { return is_function; }

    void set_symbol_type(string symbol_type) { this->symbol_type = symbol_type; }
    void set_data_type(string data_type) { this->data_type = data_type; }
    void set_parameters(vector<string> parameters) { this->parameters = parameters; }
    void set_array_size(int array_size) { this->array_size = array_size; this->is_array = (array_size > 0); }
    void set_array(bool is_array) { this->is_array = is_array; }
    void set_function(bool is_function) { this->is_function = is_function; }

    ~symbol_info() = default;
};

#endif
