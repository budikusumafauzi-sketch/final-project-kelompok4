#include <iostream>

#include "data.cpp"
#include "util.cpp"
#include "gerbang_masuk.cpp"
#include "gerbang_keluar.cpp"
#include "admin.cpp"

using namespace std;

int main() {
    int pilihan;

MENU_UTAMA:
    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                SMART PARKING SYSTEM              \n";
    cout << "==================================================\n";
    cout << "Tarif Motor        : " << formatRupiah(tarifMotor) << " / jam\n";
    cout << "Tarif Mobil        : " << formatRupiah(tarifMobil) << " / jam\n";
    cout << "Denda Karcis Hilang: " << formatRupiah(dendaKarcisHilang) << "\n";
    cout << "--------------------------------------------------\n";
    cout << "1. GERBANG MASUK\n";
    cout << "2. GERBANG KELUAR\n";
    cout << "3. DASHBOARD ADMIN\n";
    cout << "0. KELUAR PROGRAM\n";
    cout << "--------------------------------------------------\n";
    pilihan = (int)inputAngka("Pilih menu: ");

    switch (pilihan) {
        case 1:
            gerbangMasuk();
            jeda();
            goto MENU_UTAMA;
        case 2:
            gerbangKeluar();
            jeda();
            goto MENU_UTAMA;
        case 3:
            dashboardAdmin();
            goto MENU_UTAMA;
        case 0:
            bersihkanLayar();
            cout << "Terima kasih telah menggunakan SMART PARKING SYSTEM.\n";
            cout << "Program selesai.\n";
            return 0;
        default:
            cout << "Pilihan menu tidak tersedia.\n";
            jeda();
            goto MENU_UTAMA;
    }
}
