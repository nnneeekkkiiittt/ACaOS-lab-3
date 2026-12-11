#include <parser/parser.hpp>

#include <vector>
#include <string>

using namespace std;

optional<Contact> parseContact(string& s) {
    Contact contact;
    int field = 0;

    for (char ch : s) {
        if (ch == ';') {
            field++;

            if (field >= 4) {
                return nullopt;
            }

            continue;
        }

        switch (field) {
            case 0:
                contact.second_name += ch;
                break;

            case 1:
                contact.first_name += ch;
                break;

            case 2:
                contact.patronymic += ch;
                break;

            case 3:
                contact.phone_number += ch;
                break;
        }
    }

    if (field != 3) {
        return nullopt;
    }

    if (contact.second_name.empty() ||
        contact.first_name.empty() ||
        contact.patronymic.empty() ||
        contact.phone_number.empty()) {
        return nullopt;
    }

    return contact;
}