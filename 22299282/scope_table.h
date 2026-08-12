#ifndef SCOPE_TABLE_H
#define SCOPE_TABLE_H

#include "symbol_info.h"

class scope_table {
private:
    int bucket_count;
    int unique_id;
    scope_table *parent_scope;
    vector<list<symbol_info *>> table;

    int hash_function(string name) {
        unsigned long long hash_value = 5381;
        for (unsigned char ch : name) {
            hash_value = ((hash_value << 5) + hash_value) + ch;
        }
        return (int)(hash_value % bucket_count);
    }

public:
    scope_table() : bucket_count(10), unique_id(0), parent_scope(NULL), table(bucket_count) {}

    scope_table(int bucket_count, int unique_id, scope_table *parent_scope)
        : bucket_count(bucket_count), unique_id(unique_id), parent_scope(parent_scope), table(bucket_count) {}

    scope_table *get_parent_scope() { return parent_scope; }
    int get_unique_id() { return unique_id; }

    symbol_info *lookup_in_scope(symbol_info *symbol) {
        if (!symbol) return NULL;
        int index = hash_function(symbol->getname());
        for (symbol_info *entry : table[index]) {
            if (entry && entry->getname() == symbol->getname()) {
                return entry;
            }
        }
        return NULL;
    }

    bool insert_in_scope(symbol_info *symbol) {
        if (!symbol) return false;
        if (lookup_in_scope(symbol) != NULL) return false;

        int index = hash_function(symbol->getname());
        table[index].push_back(symbol);
        return true;
    }

    bool delete_from_scope(symbol_info *symbol) {
        if (!symbol) return false;
        int index = hash_function(symbol->getname());
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (*it && (*it)->getname() == symbol->getname()) {
                table[index].erase(it);
                return true;
            }
        }
        return false;
    }

    void print_scope_table(ostream &outlog) {
        outlog << "ScopeTable # " << unique_id << endl;

        for (int i = 0; i < bucket_count; ++i) {
            if (table[i].empty()) continue;

            outlog << "  " << i << " --> ";
            bool first = true;
            for (symbol_info *entry : table[i]) {
                if (!first) outlog << "   ";
                outlog << "<" << entry->getname() << ", " << entry->gettype() << ">";
                first = false;
            }
            outlog << endl;
        }
        outlog << endl;
    }

    ~scope_table() {
        for (auto &bucket : table) {
            for (symbol_info *entry : bucket) {
                delete entry;
            }
            bucket.clear();
        }
    }
};

#endif
