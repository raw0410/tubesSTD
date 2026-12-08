#include "tubes.h"

int main() {
    ListMember LM;
    ListKelas LK;
    Tanggal hariIni = {23, 11, 2026};

    buatListMember(LM);
    buatListKelas(LK);

    int menu = -1;
    while (menu != 0) {
        cout << "\n=== KELAS LATIHAN PUSAT KEBUGARAN ===\n";
        cout << "1. Tambah Member\n";
        cout << "2. Tambah Kelas\n";
        cout << "3. Daftarkan Member ke Kelas\n";
        cout << "4. Nonaktifkan Member Masa Aktif Habis\n";
        cout << "5. Tampilkan Jadwal Kelas Member per Hari\n";
        cout << "6. Perpanjang Masa Aktif & Upgrade Paket\n";
        cout << "7. Absensi Kehadiran Member\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> menu;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            menu = -1;
            continue;
        }
        cin.ignore();

        if (menu == 1) {
            InfoMember m;
            cout << "Nomor Member                : ";
            cin >> m.nomorMember;
            cin.ignore();
            cout << "Nama                        : ";
            getline(cin, m.nama);
            cout << "Jenis Paket (Reguler/VIP)   : ";
            getline(cin, m.jenisPaket);
            cout << "Masa Aktif s.d. (dd mm yyyy): ";
            cin >> m.masaAktif.hari >> m.masaAktif.bulan >> m.masaAktif.tahun;
            cin.ignore();

            if (tambahMember(LM, m, hariIni)) {
                cout << "Member berhasil ditambahkan.\n";
            } else {
                cout << "Nomor member sudah terdaftar.\n";
            }
        } else if (menu == 2) {
            InfoKelas k;
            cout << "Kode Kelas         : ";
            getline(cin, k.kodeKelas);
            cout << "Nama Kelas         : ";
            getline(cin, k.namaKelas);
            cout << "Instruktur         : ";
            getline(cin, k.instruktur);
            cout << "Hari (Senin-Minggu): ";
            getline(cin, k.hari);
            cout << "Kapasitas          : ";
            cin >> k.kapasitas;
            cin.ignore();

            if (tambahKelas(LK, k)) {
                cout << "Kelas berhasil ditambahkan.\n";
            } else {
                cout << "Kode kelas sudah terdaftar.\n";
            }
        } else if (menu == 3) {
            int id;
            string kode;
            cout << "Nomor Member : ";
            cin >> id;
            cin.ignore();
            cout << "Kode Kelas   : ";
            getline(cin, kode);
            daftarKelas(LM, LK, id, kode, hariIni);
        } else if (menu == 4) {
            nonaktifkanMemberHabis(LM, hariIni);
        } else if (menu == 5) {
            int id;
            cout << "Nomor Member : ";
            cin >> id;
            cin.ignore();
            lihatJadwalMember(LM, id);
        } else if (menu == 6) {
            int id, tambah;
            char upg;
            cout << "Nomor Member                : ";
            cin >> id;
            cout << "Tambah masa aktif (hari)    : ";
            cin >> tambah;
            cout << "Upgrade ke paket VIP? (y/n) : ";
            cin >> upg;
            cin.ignore();
            perpanjangDanUpgrade(LM, id, tambah, (upg == 'y' || upg == 'Y'), hariIni);
        } else if (menu == 7) {
            int id;
            string kode;
            cout << "Nomor Member : ";
            cin >> id;
            cin.ignore();
            cout << "Kode Kelas   : ";
            getline(cin, kode);
            isiAbsensi(LM, id, kode);
        } else if (menu != 0) {
            cout << "Menu tidak valid.\n";
        }
    }

    return 0;
}
