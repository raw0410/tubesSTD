#include "tubes.h"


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
    adrMember bantu = LM.first;
    while (bantu != nullptr) {
        if (bantu->info.nomorMember == nomorMember) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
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

int hitungPesertaKelas(ListMember LM, adrKelas k) {
    int total = 0;
    adrMember m = LM.first;
    while (m != nullptr) {
        adrRelasi r = m->firstRelasi;
        while (r != nullptr) {
            if (r->kelas == k) {
                total++;
            }
            r = r->next;
        }
        m = m->next;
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
    LM.first = nullptr;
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
    baru->next = nullptr;

    if (LM.first == nullptr) {
        LM.first = baru;
    } else {
        adrMember bantu = LM.first;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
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

    if (hitungPesertaKelas(LM, k) >= k->info.kapasitas) {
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

void nonaktifkanMemberHabis(ListMember& LM, Tanggal hariIni) {
    adrMember m = LM.first;
    int jumlahDinonaktifkan = 0;

    while (m != nullptr) {
        if (!masihAktif(m->info.masaAktif, hariIni) && (m->info.statusAktif || m->firstRelasi != nullptr)) {
            adrRelasi r = m->firstRelasi;
            while (r != nullptr) {
                adrRelasi hapus = r;
                r = r->next;
                delete hapus;
            }
            m->firstRelasi = nullptr;
            m->info.statusAktif = false;
            jumlahDinonaktifkan++;

            cout << "Member " << m->info.nama << " (" << m->info.nomorMember << ") dinonaktifkan beserta seluruh relasinya.\n";
        }
        m = m->next;
    }

    if (jumlahDinonaktifkan == 0) {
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

    string daftarHari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};
    for (int i = 0; i < 7; i++) {
        bool ada = false;
        adrRelasi r = m->firstRelasi;
        while (r != nullptr) {
            if (r->kelas->info.hari == daftarHari[i]) {
                if (!ada) {
                    cout << daftarHari[i] << ":\n";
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
