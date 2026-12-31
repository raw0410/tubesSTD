#include "tubes.h"

const string DAFTAR_HARI[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};

string hurufKecil(string s) {
    for (char& ch : s) ch = tolower((unsigned char)ch);
    return s;
}

string formatTanggal(Tanggal t) {
    string h = (t.hari < 10 ? "0" : "") + to_string(t.hari);
    string b = (t.bulan < 10 ? "0" : "") + to_string(t.bulan);
    return h + "/" + b + "/" + to_string(t.tahun);
}

bool masihAktif(Tanggal berlaku, Tanggal hariIni) {
    if (berlaku.tahun != hariIni.tahun) return berlaku.tahun > hariIni.tahun;
    if (berlaku.bulan != hariIni.bulan) return berlaku.bulan > hariIni.bulan;
    return berlaku.hari >= hariIni.hari;
}

int jumlahHariSebulan(int bulan, int tahun) {
    if (bulan == 2) {
        bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
        return kabisat ? 29 : 28;
    }
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) return 30;
    return 31;
}

Tanggal tambahHariTanggal(Tanggal t, int tambahHari) {
    t.hari += tambahHari;
    while (t.hari > jumlahHariSebulan(t.bulan, t.tahun)) {
        t.hari -= jumlahHariSebulan(t.bulan, t.tahun);
        t.bulan++;
        if (t.bulan > 12) {
            t.bulan = 1;
            t.tahun++;
        }
    }
    return t;
}

adrMember cariMember(ListMember LM, int nomorMember) {
    adrMember bantu = LM.root;
    while (bantu != nullptr && bantu->info.nomorMember != nomorMember) {
        bantu = nomorMember < bantu->info.nomorMember ? bantu->left : bantu->right;
    }
    return bantu;
}

adrKelas cariKelas(ListKelas LK, string kodeKelas) {
    adrKelas bantu = LK.first;
    while (bantu != nullptr) {
        if (bantu->info.kodeKelas == kodeKelas) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}

int hitungKelasMember(adrMember m) {
    int total = 0;
    adrRelasi r = m->firstRelasi;
    while (r != nullptr) {
        total++;
        r = r->next;
    }
    return total;
}

int hitungPeserta(adrMember m, adrKelas k) {
    if (m == nullptr) return 0;
    int total = hitungPeserta(m->left, k) + hitungPeserta(m->right, k);
    for (adrRelasi r = m->firstRelasi; r != nullptr; r = r->next) {
        if (r->kelas == k) total++;
    }
    return total;
}

bool sudahTerdaftar(adrMember m, string kodeKelas) {
    adrRelasi r = m->firstRelasi;
    while (r != nullptr) {
        if (r->kelas->info.kodeKelas == kodeKelas) {
            return true;
        }
        r = r->next;
    }
    return false;
}

void buatListMember(ListMember& LM) {
    LM.root = nullptr;
}

void buatListKelas(ListKelas& LK) {
    LK.first = nullptr;
}

bool tambahMember(ListMember& LM, InfoMember data, Tanggal hariIni) {
    if (cariMember(LM, data.nomorMember) != nullptr) {
        return false;
    }

    data.statusAktif = masihAktif(data.masaAktif, hariIni);
    adrMember baru = new ElmMember;
    baru->info = data;
    baru->firstRelasi = nullptr;
    baru->left = nullptr;
    baru->right = nullptr;

    // cari posisi kosong di BST
    adrMember* posisi = &LM.root;
    while (*posisi != nullptr) {
        posisi = data.nomorMember < (*posisi)->info.nomorMember ? &(*posisi)->left : &(*posisi)->right;
    }
    *posisi = baru;
    return true;
}

bool tambahKelas(ListKelas& LK, InfoKelas data) {
    if (cariKelas(LK, data.kodeKelas) != nullptr) {
        return false;
    }

    adrKelas baru = new ElmKelas;
    baru->info = data;
    baru->next = nullptr;

    if (LK.first == nullptr) {
        LK.first = baru;
    } else {
        adrKelas bantu = LK.first;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
    return true;
}

void daftarKelas(ListMember& LM, ListKelas LK, int nomorMember, string kodeKelas, Tanggal hariIni) {
    adrMember m = cariMember(LM, nomorMember);
    if (m == nullptr) {
        cout << "Member tidak ditemukan.\n";
        return;
    }

    if (!m->info.statusAktif || !masihAktif(m->info.masaAktif, hariIni)) {
        cout << "Member nonaktif atau masa aktif sudah habis (" << formatTanggal(m->info.masaAktif) << ").\n";
        return;
    }

    adrKelas k = cariKelas(LK, kodeKelas);
    if (k == nullptr) {
        cout << "Kelas tidak ditemukan.\n";
        return;
    }

    if (sudahTerdaftar(m, kodeKelas)) {
        cout << "Member sudah terdaftar di kelas tersebut.\n";
        return;
    }

    if (hitungPeserta(LM.root, k) >= k->info.kapasitas) {
        cout << "Kapasitas kelas sudah penuh.\n";
        return;
    }

    if ((m->info.jenisPaket == "Reguler" || m->info.jenisPaket == "reguler") && hitungKelasMember(m) >= 2) {
        cout << "Member Reguler maksimal mengikuti 2 kelas.\n";
        return;
    }

    adrRelasi relasiBaru = new ElmRelasi;
    relasiBaru->kelas = k;
    relasiBaru->jumlahHadir = 0;
    relasiBaru->next = m->firstRelasi;
    m->firstRelasi = relasiBaru;

    cout << "Berhasil mendaftarkan " << m->info.nama << " ke kelas " << k->info.namaKelas << ".\n";
}

void nonaktifkanRekursif(adrMember m, Tanggal hariIni, int& jumlah) {
    if (m == nullptr) return;
    nonaktifkanRekursif(m->left, hariIni, jumlah);

    if (!masihAktif(m->info.masaAktif, hariIni) && (m->info.statusAktif || m->firstRelasi != nullptr)) {
        while (m->firstRelasi != nullptr) {
            adrRelasi hapus = m->firstRelasi;
            m->firstRelasi = hapus->next;
            delete hapus;
        }
        m->info.statusAktif = false;
        jumlah++;
        cout << "Member " << m->info.nama << " (" << m->info.nomorMember << ") dinonaktifkan beserta seluruh relasinya.\n";
    }

    nonaktifkanRekursif(m->right, hariIni, jumlah);
}

void nonaktifkanMemberHabis(ListMember& LM, Tanggal hariIni) {
    int jumlah = 0;
    nonaktifkanRekursif(LM.root, hariIni, jumlah);
    if (jumlah == 0) {
        cout << "Tidak ada member yang masa aktifnya habis.\n";
    }
}

void lihatJadwalMember(ListMember LM, int nomorMember) {
    adrMember m = cariMember(LM, nomorMember);
    if (m == nullptr) {
        cout << "Member tidak ditemukan.\n";
        return;
    }

    cout << "\nJadwal Kelas - " << m->info.nama << " (" << m->info.jenisPaket << "):\n";
    if (m->firstRelasi == nullptr) {
        cout << "Belum ada kelas yang diikuti.\n";
        return;
    }

    for (int i = 0; i < 7; i++) {
        bool ada = false;
        adrRelasi r = m->firstRelasi;
        while (r != nullptr) {
            if (r->kelas->info.hari == DAFTAR_HARI[i]) {
                if (!ada) {
                    cout << DAFTAR_HARI[i] << ":\n";
                    ada = true;
                }
                cout << "  - [" << r->kelas->info.kodeKelas << "] " << r->kelas->info.namaKelas
                     << " | Instruktur: " << r->kelas->info.instruktur
                     << " | Kehadiran: " << r->jumlahHadir << "x\n";
            }
            r = r->next;
        }
    }
}

void perpanjangDanUpgrade(ListMember& LM, int nomorMember, int tambahHari, bool jadiVIP, Tanggal hariIni) {
    adrMember m = cariMember(LM, nomorMember);
    if (m == nullptr) {
        cout << "Member tidak ditemukan.\n";
        return;
    }

    if (tambahHari > 0) {
        Tanggal dasar = masihAktif(m->info.masaAktif, hariIni) ? m->info.masaAktif : hariIni;
        m->info.masaAktif = tambahHariTanggal(dasar, tambahHari);
        m->info.statusAktif = true;
    }
    if (jadiVIP) {
        m->info.jenisPaket = "VIP";
    }

    cout << "Data diperbarui -> Paket: " << m->info.jenisPaket
         << ", Masa aktif s.d. " << formatTanggal(m->info.masaAktif) << ".\n";
}

void isiAbsensi(ListMember& LM, int nomorMember, string kodeKelas) {
    adrMember m = cariMember(LM, nomorMember);
    if (m == nullptr) {
        cout << "Member tidak ditemukan.\n";
        return;
    }

    if (!m->info.statusAktif) {
        cout << "Member berstatus nonaktif.\n";
        return;
    }

    adrRelasi r = m->firstRelasi;
    while (r != nullptr) {
        if (r->kelas->info.kodeKelas == kodeKelas) {
            r->jumlahHadir++;
            cout << "Absensi tercatat. Total hadir di " << r->kelas->info.namaKelas
                 << ": " << r->jumlahHadir << "x.\n";
            return;
        }
        r = r->next;
    }

    cout << "Member tidak terdaftar di kelas tersebut.\n";
}

void tampilInstrukturTerbanyak(ListMember LM, ListKelas LK) {
    if (LK.first == nullptr) {
        cout << "Belum ada kelas.\n";
        return;
    }

    int terbanyak = 0;
    string hasil = "";
    for (adrKelas k = LK.first; k != nullptr; k = k->next) {
        string nama = hurufKecil(k->info.instruktur);

        bool sudah = false;
        for (adrKelas p = LK.first; p != k; p = p->next) {
            if (hurufKecil(p->info.instruktur) == nama) sudah = true;
        }
        if (sudah) continue;

        int total = 0;
        for (adrKelas q = k; q != nullptr; q = q->next) {
            if (hurufKecil(q->info.instruktur) == nama) total += hitungPeserta(LM.root, q);
        }

        if (total > terbanyak) {
            terbanyak = total;
            hasil = "- " + k->info.instruktur + "\n";
        } else if (total == terbanyak && total > 0) {
            hasil += "- " + k->info.instruktur + "\n";
        }
    }

    if (terbanyak == 0) {
        cout << "Belum ada peserta di kelas mana pun.\n";
    } else {
        cout << "Instruktur dengan peserta terbanyak (" << terbanyak << " peserta):\n" << hasil;
    }
}

void rekomendasiKelas(ListMember LM, ListKelas LK, int nomorMember, Tanggal hariIni) {
    adrMember m = cariMember(LM, nomorMember);
    if (m == nullptr) {
        cout << "Member tidak ditemukan.\n";
        return;
    }
    if (!m->info.statusAktif || !masihAktif(m->info.masaAktif, hariIni)) {
        cout << "Member nonaktif atau masa aktif sudah habis.\n";
        return;
    }
    if (m->info.jenisPaket == "Reguler" && hitungKelasMember(m) >= 2) {
        cout << "Member Reguler sudah mencapai batas 2 kelas.\n";
        return;
    }

    bool ada = false;
    for (int i = 0; i < 7; i++) {
        bool hariTerisi = false;
        for (adrRelasi r = m->firstRelasi; r != nullptr; r = r->next) {
            if (r->kelas->info.hari == DAFTAR_HARI[i]) hariTerisi = true;
        }
        if (hariTerisi) continue;

        for (adrKelas k = LK.first; k != nullptr; k = k->next) {
            int sisa = k->info.kapasitas - hitungPeserta(LM.root, k);
            if (k->info.hari == DAFTAR_HARI[i] && sisa > 0) {
                cout << DAFTAR_HARI[i] << ": [" << k->info.kodeKelas << "] " << k->info.namaKelas
                     << " | Instruktur: " << k->info.instruktur << " | Sisa: " << sisa << "\n";
                ada = true;
            }
        }
    }
    if (!ada) cout << "Tidak ada kelas yang bisa direkomendasikan.\n";
}

string bacaTeks(string label) {
    string s;
    while (true) {
        cout << label;
        if (!getline(cin, s)) throw 0; // input habis, program berhenti
        if (!s.empty() && s.back() == '\r') s.pop_back();
        if (!s.empty()) return s;
        cout << "Tidak boleh kosong.\n";
    }
}

bool keAngka(string s, int& n) {
    if (s.empty() || s.length() > 9) return false;
    n = 0;
    for (char ch : s) {
        if (ch < '0' || ch > '9') return false;
        n = n * 10 + (ch - '0');
    }
    return true;
}

int bacaAngka(string label, int minimal) {
    while (true) {
        int n;
        if (keAngka(bacaTeks(label), n) && n >= minimal) return n;
        cout << "Masukkan angka bulat minimal " << minimal << ".\n";
    }
}

Tanggal bacaTanggal(string label) {
    while (true) {
        string s = bacaTeks(label);
        size_t a = s.find(' ');
        size_t b = s.find(' ', a + 1);
        Tanggal t;
        if (a != string::npos && b != string::npos
            && keAngka(s.substr(0, a), t.hari)
            && keAngka(s.substr(a + 1, b - a - 1), t.bulan)
            && keAngka(s.substr(b + 1), t.tahun)
            && t.tahun >= 2000 && t.tahun <= 2100 && t.bulan >= 1 && t.bulan <= 12
            && t.hari >= 1 && t.hari <= jumlahHariSebulan(t.bulan, t.tahun)) {
            return t;
        }
        cout << "Tanggal tidak valid. Contoh: 31 12 2026\n";
    }
}

string bacaPaket() {
    while (true) {
        string s = hurufKecil(bacaTeks("Jenis Paket (Reguler/VIP)   : "));
        if (s == "reguler") return "Reguler";
        if (s == "vip") return "VIP";
        cout << "Pilihan hanya Reguler atau VIP.\n";
    }
}

string bacaHari() {
    const string hari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};
    while (true) {
        string s = hurufKecil(bacaTeks("Hari (Senin-Minggu): "));
        for (int i = 0; i < 7; i++) {
            if (s == hurufKecil(hari[i])) return hari[i];
        }
        cout << "Nama hari tidak valid.\n";
    }
}