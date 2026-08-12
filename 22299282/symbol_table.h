#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "scope_table.h"

class symbol_table {
private:
    scope_table *current_scope;
    int bucket_count;
    int current_scope_id;

public:
    symbol_table(int bucket_count = 10) : bucket_count(bucket_count), current_scope_id(1) {
        current_scope = new scope_table(bucket_count, current_scope_id, NULL);
    }

    ~symbol_table() {
        while (current_scope != NULL) {
            scope_table *next = current_scope->get_parent_scope();
            delete current_scope;
            current_scope = next;
        }
    }

    void enter_scope() {
        current_scope_id++;
        current_scope = new scope_table(bucket_count, current_scope_id, current_scope);
    }

    void exit_scope() {
        if (current_scope == NULL) return;
        scope_table *parent = current_scope->get_parent_scope();
        delete current_scope;
        current_scope = parent;
    }

    bool insert(symbol_info *symbol) {
        if (symbol == NULL) return false;
        return current_scope->insert_in_scope(symbol);
    }

    symbol_info *lookup(symbol_info *symbol) {
        scope_table *temp = current_scope;
        while (temp != NULL) {
            symbol_info *found = temp->lookup_in_scope(symbol);
            if (found != NULL) return found;
            temp = temp->get_parent_scope();
        }
        return NULL;
    }

    void print_current_scope(ostream &out = cout) {
        if (current_scope != NULL) current_scope->print_scope_table(out);
    }

    void print_all_scopes(ostream &outlog) {
        outlog << "################################" << endl << endl;
        scope_table *temp = current_scope;
        while (temp != NULL) {
            temp->print_scope_table(outlog);
            temp = temp->get_parent_scope();
        }
        outlog << "################################" << endl << endl;
    }
};

#endif
