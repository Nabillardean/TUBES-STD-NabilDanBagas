#include "MLL.h"

bool semuaHuruf(string s) {
    int panjang = s.length();
    if (panjang == 0) {
        return false;
    }
    for (int i = 0; i < panjang; i++) {
        bool huruf = (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z');
        if (!huruf) {
            return false;
        }
    }
    return true;
}

bool semuaAngka(string s) {
    int panjang = s.length();
    if (panjang == 0) {
        return false;
    }
    for (int i = 0; i < panjang; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

int inputAngka(string pesan) {
    string s;
    cout << pesan;
    cin >> s;
    while (!semuaAngka(s) || s.length() > 9) {
        cout << "Input harus berupa angka (tanpa huruf, minus, atau simbol). Ulangi: ";
        cin >> s;
    }
    int hasil = 0;
    int panjang = s.length();
    for (int i = 0; i < panjang; i++) {
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}

string inputHuruf(string pesan) {
    string s;
    cout << pesan;
    cin >> s;
    while (!semuaHuruf(s)) {
        cout << "Input harus berupa huruf saja (tanpa angka, spasi, atau simbol). Ulangi: ";
        cin >> s;
    }
    return s;
}

string pilihRole() {
    int r;
    cout << "  1. Tank" << endl;
    cout << "  2. Fighter" << endl;
    cout << "  3. Assassin" << endl;
    cout << "  4. Mage" << endl;
    cout << "  5. Marksman" << endl;
    cout << "  6. Support" << endl;
    r = inputAngka("Pilihan role: ");
    if (r == 1) return "Tank";
    if (r == 2) return "Fighter";
    if (r == 3) return "Assassin";
    if (r == 4) return "Mage";
    if (r == 5) return "Marksman";
    if (r == 6) return "Support";
    return "";
}

bool tambahRole(adrHero &p, string namaRole) {
    if (namaRole == "") {
        cout << "Pilihan role tidak valid." << endl;
        return false;
    }
    if (jumlahChild(p) >= 2) {
        cout << "Hero " << p->info.nama << " sudah punya 2 role (maksimal 2)." << endl;
        return false;
    }
    if (findChild(p, namaRole) != nullptr) {
        cout << "Hero " << p->info.nama << " sudah memiliki role " << namaRole << "." << endl;
        return false;
    }
    insertChild(p, createElemenRole(namaRole));
    return true;
}

adrHero pilihHero(ListHero L) {
    int cara;
    adrHero p = nullptr;
    cout << "Cari hero berdasarkan:" << endl;
    cout << "  1. ID" << endl;
    cout << "  2. Nama" << endl;
    cara = inputAngka("Pilihan: ");
    if (cara == 1) {
        int id = inputAngka("Masukkan ID hero: ");
        p = findParent(L, id);
    } else if (cara == 2) {
        string nama = inputHuruf("Masukkan nama hero: ");
        p = findParentNama(L, nama);
    } else {
        cout << "Pilihan tidak valid." << endl;
        return nullptr;
    }
    if (p == nullptr) {
        cout << "Hero tidak ditemukan." << endl;
    }
    return p;
}

void tambahHeroAwal(ListHero &L, int id, string nama, string tipe, string kesulitan,
                    int ap, string role1, string role2) {
    adrHero p = createElemenHero(id, nama, tipe, kesulitan, ap);
    insertParent(L, p);
    tambahRole(p, role1);
    if (role2 != "") {
        tambahRole(p, role2);
    }
}

void isiDataAwal(ListHero &L) {
    tambahHeroAwal(L, 1,  "Layla",     "Physical", "Mudah",  129, "Marksman", "");
    tambahHeroAwal(L, 2,  "Miya",      "Physical", "Mudah",  120, "Marksman", "");
    tambahHeroAwal(L, 3,  "Tigreal",   "Physical", "Mudah",  115, "Tank", "");
    tambahHeroAwal(L, 4,  "Alucard",   "Physical", "Mudah",  125, "Fighter", "Assassin");
    tambahHeroAwal(L, 5,  "Eudora",    "Magic",    "Mudah",  55,  "Mage", "");
    tambahHeroAwal(L, 6,  "Nana",      "Magic",    "Mudah",  52,  "Mage", "Support");
    tambahHeroAwal(L, 7,  "Zilong",    "Physical", "Mudah",  122, "Fighter", "Assassin");
    tambahHeroAwal(L, 8,  "Saber",     "Physical", "Mudah",  124, "Assassin", "");
    tambahHeroAwal(L, 9,  "Franco",    "Physical", "Sedang", 112, "Tank", "");
    tambahHeroAwal(L, 10, "Balmond",   "Physical", "Mudah",  118, "Fighter", "");
    tambahHeroAwal(L, 11, "Gusion",    "Magic",    "Sulit",  60,  "Assassin", "");
    tambahHeroAwal(L, 12, "Lancelot",  "Physical", "Sulit",  126, "Assassin", "Fighter");
    tambahHeroAwal(L, 13, "Kagura",    "Magic",    "Sulit",  54,  "Mage", "");
    tambahHeroAwal(L, 14, "Chou",      "Physical", "Sulit",  121, "Fighter", "");
    tambahHeroAwal(L, 15, "Angela",    "Magic",    "Mudah",  51,  "Support", "");
    tambahHeroAwal(L, 16, "Estes",     "Magic",    "Mudah",  50,  "Support", "");
    tambahHeroAwal(L, 17, "Johnson",   "Physical", "Sedang", 110, "Tank", "Support");
    tambahHeroAwal(L, 18, "Granger",   "Physical", "Sulit",  130, "Marksman", "");
    tambahHeroAwal(L, 19, "Lunox",     "Magic",    "Sedang", 53,  "Mage", "Support");
    tambahHeroAwal(L, 20, "Khufra",    "Physical", "Sedang", 113, "Tank", "");
    tambahHeroAwal(L, 21, "Hayabusa",  "Physical", "Sulit",  123, "Assassin", "");
    tambahHeroAwal(L, 22, "Esmeralda", "Magic",    "Sedang", 49,  "Tank", "Mage");
}

void menuTampilByRole(ListHero L) {
    cout << "Tampilkan hero dengan role:" << endl;
    string role = pilihRole();
    if (role == "") {
        cout << "Pilihan role tidak valid." << endl;
    } else {
        printByRole(L, role);
    }
}

void menuTambahHero(ListHero &L) {
    string nama, tipe, kesulitan, role;
    int id, t, k, ap;
    string lagi;

    id = inputAngka("ID Hero: ");
    while (findParent(L, id) != nullptr) {
        cout << "ID " << id << " sudah dipakai hero lain. Masukkan ID yang belum ada." << endl;
        id = inputAngka("ID Hero: ");
    }
    nama = inputHuruf("Nama Hero: ");
    if (findParentNama(L, nama) != nullptr) {
        cout << "Hero " << nama << " sudah ada." << endl;
        return;
    }

    t = inputAngka("Tipe Damage (1. Physical 2. Magic): ");
    while (t != 1 && t != 2) {
        cout << "Pilihan tidak valid! Hanya boleh 1 atau 2." << endl;
        t = inputAngka("Tipe Damage (1. Physical 2. Magic): ");
    }
    if (t == 1) {
        tipe = "Physical";
    } else {
        tipe = "Magic";
    }

    k = inputAngka("Kesulitan (1. Mudah 2. Sedang 3. Sulit): ");
    while (k < 1 || k > 3) {
        cout << "Pilihan tidak valid! Hanya boleh 1, 2, atau 3." << endl;
        k = inputAngka("Kesulitan (1. Mudah 2. Sedang 3. Sulit): ");
    }
    if (k == 1) {
        kesulitan = "Mudah";
    } else if (k == 2) {
        kesulitan = "Sedang";
    } else {
        kesulitan = "Sulit";
    }

    ap = inputAngka("Attack Power: ");
    while (ap <= 0) {
        cout << "Attack Power harus lebih dari 0." << endl;
        ap = inputAngka("Attack Power: ");
    }

    adrHero p = createElemenHero(id, nama, tipe, kesulitan, ap);
    insertParent(L, p);

    cout << "Hero harus punya minimal 1 role dan maksimal 2 role." << endl;
    cout << "Role pertama:" << endl;
    while (isEmptyChild(p)) {
        role = pilihRole();
        tambahRole(p, role);
    }

    cout << "Tambah role kedua? (y/n): ";
    cin >> lagi;
    while (lagi != "y" && lagi != "Y" && lagi != "n" && lagi != "N") {
        cout << "Pilihan tidak valid! Hanya boleh y atau n." << endl;
        cout << "Tambah role kedua? (y/n): ";
        cin >> lagi;
    }
    if (lagi == "y" || lagi == "Y") {
        cout << "Role kedua:" << endl;
        role = pilihRole();
        tambahRole(p, role);
    }
    cout << "Hero berhasil ditambahkan." << endl;
}

void menuCariHero(ListHero L) {
    adrHero p = pilihHero(L);
    if (p != nullptr) {
        cout << "Hero ditemukan:" << endl;
        printHero(p);
    }
}

void menuHapusHero(ListHero &L) {
    adrHero p = pilihHero(L);
    if (p != nullptr) {
        string nama = p->info.nama;
        deleteParent(L, p);
        cout << "Hero " << nama << " beserta seluruh role-nya berhasil dihapus." << endl;
        cout << "ID hero yang lebih besar sudah bergeser turun mengisi kekosongan." << endl;
    }
}

void menuTambahRole(ListHero L) {
    adrHero p = pilihHero(L);
    if (p == nullptr) {
        return;
    }
    printHero(p);
    if (jumlahChild(p) >= 2) {
        cout << "Tidak bisa menambah role: hero " << p->info.nama
             << " sudah punya 2 role (maksimal 2)." << endl;
        return;
    }
    cout << "Role yang ditambahkan:" << endl;
    string role = pilihRole();
    if (tambahRole(p, role)) {
        cout << "Role berhasil ditambahkan." << endl;
        printHero(p);
    }
}

void menuCariRole(ListHero L) {
    adrHero p = pilihHero(L);
    if (p == nullptr) {
        return;
    }
    cout << "Role yang dicari:" << endl;
    string role = pilihRole();
    if (role != "" && findChild(p, role) != nullptr) {
        cout << "Role " << role << " DITEMUKAN pada hero " << p->info.nama << "." << endl;
    } else if (role == "") {
        cout << "Pilihan role tidak valid." << endl;
    } else {
        cout << "Role " << role << " TIDAK ditemukan pada hero " << p->info.nama << "." << endl;
    }
}

void menuHapusRole(ListHero L) {
    adrHero p = pilihHero(L);
    if (p == nullptr) {
        return;
    }
    printHero(p);
    cout << "Role yang dihapus:" << endl;
    string lama = pilihRole();
    if (lama == "" || findChild(p, lama) == nullptr) {
        cout << "Role tidak ditemukan pada hero " << p->info.nama << "." << endl;
        return;
    }

    if (jumlahChild(p) == 1) {
        cout << "Hero " << p->info.nama << " hanya punya 1 role. Pilih role pengganti." << endl;
        cout << "(Input selain 1-6 akan membatalkan penghapusan)" << endl;
        bool berhasil = false;
        bool batal = false;
        while (!berhasil && !batal) {
            string baru = pilihRole();
            if (baru == "") {
                batal = true;
                cout << "Penghapusan dibatalkan." << endl;
            } else {
                berhasil = tambahRole(p, baru);
            }
        }
        if (berhasil) {
            deleteChild(p, lama);
            cout << "Role " << lama << " berhasil diganti." << endl;
            printHero(p);
        }
    } else {
        deleteChild(p, lama);
        cout << "Role berhasil dihapus." << endl;
        printHero(p);
    }
}

void menuCariByDamageType(ListHero L) {
    int t = inputAngka("Tipe Damage (1. Physical 2. Magic): ");
    while (t != 1 && t != 2) {
        cout << "Pilihan tidak valid! Hanya boleh 1 atau 2." << endl;
        t = inputAngka("Tipe Damage (1. Physical 2. Magic): ");
    }
    string tipe;
    if (t == 1) {
        tipe = "Physical";
    } else {
        tipe = "Magic";
    }
    findByDamageType(L, tipe);
}

void menuFilterByDifficulty(ListHero L) {
    int k = inputAngka("Kesulitan (1. Mudah 2. Sedang 3. Sulit): ");
    while (k < 1 || k > 3) {
        cout << "Pilihan tidak valid! Hanya boleh 1, 2, atau 3." << endl;
        k = inputAngka("Kesulitan (1. Mudah 2. Sedang 3. Sulit): ");
    }
    string kesulitan;
    if (k == 1) {
        kesulitan = "Mudah";
    } else if (k == 2) {
        kesulitan = "Sedang";
    } else {
        kesulitan = "Sulit";
    }
    filterByDifficulty(L, kesulitan);
}

void tampilMenu() {
    cout << endl << "=========== MENU HERO MOBILE LEGENDS (MLL) ===========" << endl;
    cout << "  1. Tampilkan semua hero beserta role" << endl;
    cout << "  2. Tampilkan hero berdasarkan role" << endl;
    cout << "  3. Tambah hero" << endl;
    cout << "  4. Cari hero" << endl;
    cout << "  5. Hapus hero beserta role-nya" << endl;
    cout << "  6. Tambah role ke hero" << endl;
    cout << "  7. Cari role pada hero" << endl;
    cout << "  8. Hapus role dari hero" << endl;
    cout << "  9. Reset ke data awal" << endl;
    cout << " 10. Kosongkan semua data" << endl;
    cout << " 11. Cari hero berdasarkan tipe damage" << endl;
    cout << " 12. Filter hero berdasarkan kesulitan" << endl;
    cout << " 13. Tampilkan hero multi-role" << endl;
    cout << "  0. Keluar" << endl;
    cout << "======================================================" << endl;
}

int main() {
    ListHero L;
    createParent(L);
    isiDataAwal(L);

    int pilih = -1;
    while (pilih != 0) {
        tampilMenu();
        pilih = inputAngka("Pilih menu: ");
        cout << endl;
        switch (pilih) {
            case 1:  printAll(L);                break;
            case 2:  menuTampilByRole(L);        break;
            case 3:  menuTambahHero(L);          break;
            case 4:  menuCariHero(L);            break;
            case 5:  menuHapusHero(L);           break;
            case 6:  menuTambahRole(L);          break;
            case 7:  menuCariRole(L);            break;
            case 8:  menuHapusRole(L);           break;
            case 9:
                hapusSemua(L);
                createParent(L);
                isiDataAwal(L);
                cout << "Data direset ke data awal." << endl;
                break;
            case 10:
                hapusSemua(L);
                createParent(L);
                cout << "Semua data dihapus. Parent List baru (kosong) dibuat." << endl;
                break;
            case 11: menuCariByDamageType(L);    break;
            case 12: menuFilterByDifficulty(L);  break;
            case 13: findMultiRole(L);           break;
            case 0:  cout << "Program selesai." << endl; break;
            default: cout << "Menu tidak valid." << endl;
        }
    }

    hapusSemua(L);
    return 0;
}
