#ifndef TUBES_H
#define TUBES_H

#include <iostream>
#include <string>

using namespace std;

struct ElmKelas;
struct ElmRelasi;
struct ElmMember;

typedef ElmKelas* adrKelas;
typedef ElmRelasi* adrRelasi;
typedef ElmMember* adrMember;

struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct InfoKelas {
    string kodeKelas;
    string namaKelas;
    string instruktur;
    string hari;
    int kapasitas;
};

struct ElmKelas {
    InfoKelas info;
    adrKelas next;
};

struct ListKelas {
    adrKelas first;
};

struct ElmRelasi {
    adrKelas kelas;
    int jumlahHadir;
    adrRelasi next;
};

struct InfoMember {
    int nomorMember;
    string nama;
    string jenisPaket;
    Tanggal masaAktif;
    bool statusAktif;
};

struct ElmMember {
    InfoMember info;
    adrRelasi firstRelasi;
    adrMember left;
    adrMember right;
};

struct ListMember {
    adrMember root;
};

void buatListMember(ListMember& LM);
void buatListKelas(ListKelas& LK);
bool tambahMember(ListMember& LM, InfoMember data, Tanggal hariIni);
bool tambahKelas(ListKelas& LK, InfoKelas data);

void daftarKelas(ListMember& LM, ListKelas LK, int nomorMember, string kodeKelas, Tanggal hariIni);
void nonaktifkanMemberHabis(ListMember& LM, Tanggal hariIni);
void lihatJadwalMember(ListMember LM, int nomorMember);

void perpanjangDanUpgrade(ListMember& LM, int nomorMember, int tambahHari, bool jadiVIP, Tanggal hariIni);
void isiAbsensi(ListMember& LM, int nomorMember, string kodeKelas);

void tampilInstrukturTerbanyak(ListMember LM, ListKelas LK);
void rekomendasiKelas(ListMember LM, ListKelas LK, int nomorMember, Tanggal hariIni);
string hurufKecil(string s);

string bacaTeks(string label);
int bacaAngka(string label, int minimal);
Tanggal bacaTanggal(string label);
string bacaPaket();
string bacaHari();

#endif
