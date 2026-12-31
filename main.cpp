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
        cout << "8. Instruktur dengan Peserta Terbanyak\n";
        cout << "9. Rekomendasi Kelas di Hari Kosong\n";
        cout << "0. Keluar\n";
        menu = bacaAngka("Pilih menu: ", 0);

        if (menu == 1) {
            InfoMember m;
            m.nomorMember = bacaAngka("Nomor Member                : ", 1);
            m.nama = bacaTeks("Nama                        : ");
            m.jenisPaket = bacaPaket();
            m.masaAktif = bacaTanggal("Masa Aktif s.d. (dd mm yyyy): ");
            if (tambahMember(LM, m, hariIni)) cout << "Member berhasil ditambahkan.\n";
            else cout << "Nomor member sudah terdaftar.\n";
        } else if (menu == 2) {
            InfoKelas k;
            k.kodeKelas = bacaTeks("Kode Kelas         : ");
            k.namaKelas = bacaTeks("Nama Kelas         : ");
            k.instruktur = bacaTeks("Instruktur         : ");
            k.hari = bacaHari();
            k.kapasitas = bacaAngka("Kapasitas          : ", 1);
            if (tambahKelas(LK, k)) cout << "Kelas berhasil ditambahkan.\n";
            else cout << "Kode kelas sudah terdaftar.\n";
        } else if (menu == 3) {
            int id = bacaAngka("Nomor Member : ", 1);
            string kode = bacaTeks("Kode Kelas   : ");
            daftarKelas(LM, LK, id, kode, hariIni);
        } else if (menu == 4) {
            nonaktifkanMemberHabis(LM, hariIni);
        } else if (menu == 5) {
            lihatJadwalMember(LM, bacaAngka("Nomor Member : ", 1));
        } else if (menu == 6) {
            int id = bacaAngka("Nomor Member                : ", 1);
            int tambah = bacaAngka("Tambah masa aktif (hari)    : ", 0);
            string upg = hurufKecil(bacaTeks("Upgrade ke paket VIP? (y/n) : "));
            perpanjangDanUpgrade(LM, id, tambah, upg == "y", hariIni);
        } else if (menu == 7) {
            int id = bacaAngka("Nomor Member : ", 1);
            string kode = bacaTeks("Kode Kelas   : ");
            isiAbsensi(LM, id, kode);
        } else if (menu == 8) {
            tampilInstrukturTerbanyak(LM, LK);
        } else if (menu == 9) {
            rekomendasiKelas(LM, LK, bacaAngka("Nomor Member : ", 1), hariIni);
        } else if (menu != 0) {
            cout << "Menu tidak valid.\n";
        }
    }
    return 0;
}