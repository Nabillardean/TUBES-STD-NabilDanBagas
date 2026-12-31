#include "MLL.h"

void createParent(ListHero &L) {
    L.first = nullptr;
}

bool isEmptyParent(ListHero L) {
    return L.first == nullptr;
}

adrHero createElemenHero(int id, string nama, string tipe, string kesulitan, int ap) {
    adrHero p = new elemenHero;
    p->info.id = id;
    p->info.nama = nama;
    p->info.tipeDamage = tipe;
    p->info.kesulitan = kesulitan;
    p->info.attackPower = ap;
    p->next = nullptr;
    createChild(p);
    return p;
}

void insertParent(ListHero &L, adrHero p) {
    if (isEmptyParent(L) || p->info.id < L.first->info.id) {
        p->next = L.first;
        L.first = p;
    } else {
        adrHero prev = L.first;
        while (prev->next != nullptr && prev->next->info.id < p->info.id) {
            prev = prev->next;
        }
        p->next = prev->next;
        prev->next = p;
    }
}

adrHero findParent(ListHero L, int id) {
    adrHero p = L.first;
    while (p != nullptr) {
        if (p->info.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrHero findParentNama(ListHero L, string nama) {
    adrHero p = L.first;
    while (p != nullptr) {
        if (p->info.nama == nama) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

int jumlahParent(ListHero L) {
    int jumlah = 0;
    adrHero p = L.first;
    while (p != nullptr) {
        jumlah++;
        p = p->next;
    }
    return jumlah;
}

void geserID(ListHero &L, int idHapus) {
    adrHero p = L.first;
    while (p != nullptr) {
        if (p->info.id > idHapus) {
            p->info.id = p->info.id - 1;
        }
        p = p->next;
    }
}

void deleteParent(ListHero &L, adrHero p) {
    int idHapus = p->info.id;
    if (L.first == p) {
        L.first = p->next;
    } else {
        adrHero prev = L.first;
        while (prev->next != p) {
            prev = prev->next;
        }
        prev->next = p->next;
    }
    deleteAllChild(p);
    delete p;
    geserID(L, idHapus);
}

void hapusSemua(ListHero &L) {
    while (L.first != nullptr) {
        adrHero p = L.first;
        L.first = p->next;
        deleteAllChild(p);
        delete p;
    }
}

void createChild(adrHero &p) {
    p->firstRole = nullptr;
}

bool isEmptyChild(adrHero p) {
    return p->firstRole == nullptr;
}

adrRole createElemenRole(string nama) {
    adrRole q = new elemenRole;
    q->info.nama = nama;
    q->next = nullptr;
    return q;
}

void insertChild(adrHero &p, adrRole q) {
    if (isEmptyChild(p)) {
        p->firstRole = q;
    } else {
        adrRole last = p->firstRole;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = q;
    }
}

adrRole findChild(adrHero p, string nama) {
    adrRole q = p->firstRole;
    while (q != nullptr) {
        if (q->info.nama == nama) {
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

int jumlahChild(adrHero p) {
    int jumlah = 0;
    adrRole q = p->firstRole;
    while (q != nullptr) {
        jumlah++;
        q = q->next;
    }
    return jumlah;
}

bool deleteChild(adrHero &p, string nama) {
    adrRole q = findChild(p, nama);
    if (q == nullptr || jumlahChild(p) == 1) {
        return false;
    }
    if (p->firstRole == q) {
        p->firstRole = q->next;
    } else {
        adrRole prev = p->firstRole;
        while (prev->next != q) {
            prev = prev->next;
        }
        prev->next = q->next;
    }
    delete q;
    return true;
}

void deleteAllChild(adrHero &p) {
    while (p->firstRole != nullptr) {
        adrRole q = p->firstRole;
        p->firstRole = q->next;
        delete q;
    }
}

void printHero(adrHero p) {
    cout << "ID: " << p->info.id << endl;
    cout << "Nama hero: " << p->info.nama << endl;
    cout << "Jenis: " << p->info.tipeDamage << endl;
    cout << "Kesulitan: " << p->info.kesulitan << endl;
    cout << "Attack Power: " << p->info.attackPower << endl;
    cout << "Role: ";
    adrRole q = p->firstRole;
    while (q != nullptr) {
        cout << q->info.nama;
        if (q->next != nullptr) {
            cout << ", ";
        }
        q = q->next;
    }
    cout << endl << endl;
}

void printAll(ListHero L) {
    if (isEmptyParent(L)) {
        cout << "Data hero kosong." << endl;
        return;
    }
    cout << "========== DAFTAR HERO ==========" << endl;
    adrHero p = L.first;
    while (p != nullptr) {
        printHero(p);
        p = p->next;
    }
    cout << "Total hero: " << jumlahParent(L) << endl;
}

void printByRole(ListHero L, string nama) {
    cout << "========== HERO ROLE " << nama << " ==========" << endl;
    int jumlah = 0;
    adrHero p = L.first;
    while (p != nullptr) {
        if (findChild(p, nama) != nullptr) {
            printHero(p);
            jumlah++;
        }
        p = p->next;
    }
    if (jumlah == 0) {
        cout << "Tidak ada hero dengan role " << nama << "." << endl;
    } else {
        cout << "Total hero " << nama << ": " << jumlah << endl;
    }
}

void findByDamageType(ListHero L, string tipeDamage) {
    adrHero p = L.first;
    bool found = false;

    cout << endl << "=== Hero dengan Tipe Damage: " << tipeDamage << " ===" << endl;
    while (p != nullptr) {
        if (p->info.tipeDamage == tipeDamage) {
            found = true;
            printHero(p);
        }
        p = p->next;
    }

    if (!found) {
        cout << "Tidak ada hero dengan tipe damage " << tipeDamage << "." << endl;
    }
}

void filterByDifficulty(ListHero L, string kesulitan) {
    adrHero p = L.first;
    bool found = false;

    cout << endl << "=== Hero dengan Tingkat Kesulitan: " << kesulitan << " ===" << endl;
    while (p != nullptr) {
        if (p->info.kesulitan == kesulitan) {
            found = true;
            printHero(p);
        }
        p = p->next;
    }

    if (!found) {
        cout << "Tidak ada hero dengan tingkat kesulitan " << kesulitan << "." << endl;
    }
}

void findMultiRole(ListHero L) {
    adrHero p = L.first;
    bool found = false;

    cout << endl << "=== Hero Multi-Role (2 Role) ===" << endl;
    while (p != nullptr) {
        if (p->firstRole != nullptr && p->firstRole->next != nullptr) {
            found = true;
            printHero(p);
        }
        p = p->next;
    }

    if (!found) {
        cout << "Tidak ada hero dengan multi-role." << endl;
    }
}
