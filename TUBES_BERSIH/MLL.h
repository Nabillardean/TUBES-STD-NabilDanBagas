#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

struct elemenHero;
struct elemenRole;

typedef elemenHero *adrHero;
typedef elemenRole *adrRole;

struct Hero {
    int id;
    string nama;
    string tipeDamage;
    string kesulitan;
    int attackPower;
};

struct Role {
    string nama;
};

struct elemenHero {
    Hero info;
    adrHero next;
    adrRole firstRole;
};

struct elemenRole {
    Role info;
    adrRole next;
};

struct ListHero {
    adrHero first;
};

void createParent(ListHero &L);
bool isEmptyParent(ListHero L);
adrHero createElemenHero(int id, string nama, string tipe, string kesulitan, int ap);
void insertParent(ListHero &L, adrHero p);
adrHero findParent(ListHero L, int id);
adrHero findParentNama(ListHero L, string nama);
void deleteParent(ListHero &L, adrHero p);
int jumlahParent(ListHero L);
void geserID(ListHero &L, int idHapus);
void hapusSemua(ListHero &L);

void createChild(adrHero &p);
bool isEmptyChild(adrHero p);
adrRole createElemenRole(string nama);
void insertChild(adrHero &  p, adrRole q);
adrRole findChild(adrHero p, string nama);
bool deleteChild(adrHero &p, string nama);
int jumlahChild(adrHero p);
void deleteAllChild(adrHero &p);

void printHero(adrHero p);
void printAll(ListHero L);
void printByRole(ListHero L, string nama);

void findByDamageType(ListHero L, string tipeDamage);
void filterByDifficulty(ListHero L, string kesulitan);
void findMultiRole(ListHero L);
#endif
