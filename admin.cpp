#include <iostream>
#include <ctime>
#include <cmath>

using namespace std;

bool loginAdmin() {
    string password;
    while (true) {
        bersihkanLayar();
        cout << "==================================================\n";
        cout << "                  DASHBOARD ADMIN                 \n";
        cout << "==================================================\n";
        cout << "Masukkan 0 untuk kembali ke menu utama.\n";
        password = inputTeks("Password admin: ");
        if (password == "0") return false;
        if (password == passwordAdmin) return true;
        cout << "[ERROR] Password admin tidak sesuai.\n";
        jeda();
    }
}

void menuGantiTarif() {
    int pilihan;
    long long tarifBaru;
    do {
        bersihkanLayar();
        cout << "==================================================\n";
        cout << "                MENU GANTI TARIF                  \n";
        cout << "==================================================\n";
        cout << "Tarif Motor : " << formatRupiah(tarifMotor) << " / jam\n";
        cout << "Tarif Mobil : " << formatRupiah(tarifMobil) << " / jam\n\n";
        cout << "1. Ganti Tarif Motor\n";
        cout << "2. Ganti Tarif Mobil\n";
        cout << "0. Kembali\n";
        pilihan = (int)inputAngka("Pilih menu: ");
        if (pilihan == 1 || pilihan == 2) {
            tarifBaru = inputAngka("Masukkan tarif baru per jam: Rp");
            if (tarifBaru > 0) {
                if (pilihan == 1) tarifMotor = tarifBaru;
                else tarifMobil = tarifBaru;
                cout << "Tarif kendaraan berhasil diperbarui.\n";
            } else {
                cout << "Tarif harus lebih besar dari nol.\n";
            }
            jeda();
        } else if (pilihan != 0) {
            cout << "Pilihan tidak tersedia.\n";
            jeda();
        }
    } while (pilihan != 0);
}

void tampilkanInformasiKeuangan() {
    long long totalMotor = 0;
    long long totalMobil = 0;
    long long totalDenda = 0;
    long long totalPendapatan = 0;
    int jumlahMotor = 0;
    int jumlahMobil = 0;
    int jumlahKarcisHilang = 0;
    int kendaraanAktif = 0;
    int jumlahJamMasuk[24] = {0};
    int jumlahDataJam = 0;
    double jumlahSin = 0.0;
    double jumlahCos = 0.0;
    int rataRataMenit = 0;
    int jamRataRata = 0;
    int menitRataRata = 0;
    int jamTeramai = 0;
    int jumlahTeramai = 0;
    int i;
    tm* informasiWaktu;

    for (i = 0; i < jumlahDataKendaraan; i++) {
        if (statusParkirAktif[i] && !statusParkirLunas[i]) kendaraanAktif++;

        informasiWaktu = localtime(&waktuMasukParkir[i]);
        if (informasiWaktu != NULL) {
            int menitDalamHari = informasiWaktu->tm_hour * 60 + informasiWaktu->tm_min;
            double sudut = (2.0 * 3.14159265358979323846 * menitDalamHari) / 1440.0;
            jumlahJamMasuk[informasiWaktu->tm_hour]++;
            jumlahSin += sin(sudut);
            jumlahCos += cos(sudut);
            jumlahDataJam++;
        }
    }

    for (i = 0; i < jumlahDataTransaksi; i++) {
        if (transaksiJenis[i] == 1) {
            jumlahMotor++;
            totalMotor += transaksiBiayaParkir[i];
        } else {
            jumlahMobil++;
            totalMobil += transaksiBiayaParkir[i];
        }
        if (transaksiKarcisHilang[i]) jumlahKarcisHilang++;
        totalDenda += transaksiDendaKarcis[i];
        totalPendapatan += transaksiTotal[i];
    }

    if (jumlahDataJam > 0) {
        double sudutRataRata = atan2(jumlahSin, jumlahCos);
        if (sudutRataRata < 0) sudutRataRata += 2.0 * 3.14159265358979323846;
        rataRataMenit = (int)(sudutRataRata * 1440.0 / (2.0 * 3.14159265358979323846) + 0.5);
        if (rataRataMenit >= 1440) rataRataMenit -= 1440;
        jamRataRata = rataRataMenit / 60;
        menitRataRata = rataRataMenit % 60;
    }

    for (i = 0; i < 24; i++) {
        if (jumlahJamMasuk[i] > jumlahTeramai) {
            jumlahTeramai = jumlahJamMasuk[i];
            jamTeramai = i;
        }
    }

    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                INFORMASI KEUANGAN                \n";
    cout << "==================================================\n";
    cout << "Kendaraan masih parkir : " << kendaraanAktif << "\n";
    cout << "Total transaksi selesai: " << jumlahDataTransaksi << "\n\n";
    cout << "TRANSAKSI MOTOR\n";
    cout << "Jumlah transaksi       : " << jumlahMotor << "\n";
    cout << "Pendapatan parkir      : " << formatRupiah(totalMotor) << "\n\n";
    cout << "TRANSAKSI MOBIL\n";
    cout << "Jumlah transaksi       : " << jumlahMobil << "\n";
    cout << "Pendapatan parkir      : " << formatRupiah(totalMobil) << "\n\n";
    cout << "KARCIS HILANG\n";
    cout << "Jumlah transaksi       : " << jumlahKarcisHilang << "\n";
    cout << "Pendapatan denda       : " << formatRupiah(totalDenda) << "\n\n";
    cout << "TOTAL PENDAPATAN       : " << formatRupiah(totalPendapatan) << "\n";
    cout << "==================================================\n";

    cout << "\nHISTORI PENGUNJUNG YANG SUDAH KELUAR\n";
    cout << "--------------------------------------------------\n";
    if (jumlahDataTransaksi == 0) {
        cout << "Belum ada pengunjung yang menyelesaikan parkir.\n";
    } else {
        cout << "No. | Nopol       | Jenis | Waktu Masuk        | Waktu Keluar\n";
        cout << "--------------------------------------------------\n";
        for (i = 0; i < jumlahDataTransaksi; i++) {
            cout << i + 1 << ".  | ";
            cout << transaksiNopol[i] << " | ";
            cout << (transaksiJenis[i] == 1 ? "Motor" : "Mobil") << " | ";
            cout << formatWaktu(transaksiWaktuMasuk[i]) << " | ";
            cout << formatWaktu(transaksiWaktuKeluar[i]) << "\n";
            cout << "    Kode Tiket: " << transaksiKodeTiket[i];
            cout << " | Tarif/Jam: " << formatRupiah(transaksiTarifPerJam[i]);
            cout << " | Total: " << formatRupiah(transaksiTotal[i]) << "\n";
        }
        cout << "--------------------------------------------------\n";
    }

    cout << "\nANALISIS JAM KERAMAIAN PARKIR\n";
    cout << "--------------------------------------------------\n";
    cout << "Jumlah data kedatangan: " << jumlahDataJam << " kendaraan\n";
    if (jumlahDataJam == 0) {
        cout << "Belum ada data waktu masuk untuk dianalisis.\n";
    } else {
        cout << "Rata-rata waktu kedatangan: ";
        if (jamRataRata < 10) cout << "0";
        cout << jamRataRata << ":";
        if (menitRataRata < 10) cout << "0";
        cout << menitRataRata << "\n";
        cout << "Jam paling ramai: ";
        if (jumlahTeramai > 0) {
            if (jamTeramai < 10) cout << "0";
            cout << jamTeramai << ":00-" ;
            if (jamTeramai < 10) cout << "0";
            cout << jamTeramai << ":59";
            cout << " (" << jumlahTeramai << " kendaraan masuk)\n";
        } else {
            cout << "Belum tersedia\n";
        }
        cout << "\nJUMLAH KEDATANGAN PER JAM\n";
        for (i = 0; i < 24; i++) {
            if (jumlahJamMasuk[i] > 0) {
                if (i < 10) cout << "0";
                cout << i << ":00-" ;
                if (i < 10) cout << "0";
                cout << i << ":59 : " << jumlahJamMasuk[i] << " kendaraan\n";
            }
        }
    }
    cout << "--------------------------------------------------\n";
    cout << "Catatan: analisis memakai waktu masuk semua kendaraan\n";
    cout << "yang tercatat sejak program dijalankan.\n";

    if (kendaraanAktif > 0) {
        cout << "\nDAFTAR KENDARAAN YANG MASIH PARKIR\n";
        for (i = 0; i < jumlahDataKendaraan; i++) {
            if (statusParkirAktif[i] && !statusParkirLunas[i]) {
                cout << nopolParkir[i] << " | ";
                cout << (jenisParkir[i] == 1 ? "Motor" : "Mobil") << " | ";
                cout << kodeTiketParkir[i] << " | ";
                cout << formatWaktu(waktuMasukParkir[i]) << "\n";
            }
        }
    }
}

void gantiPasswordAdmin() {
    string passwordLama;
    string passwordBaru;
    string konfirmasi;
    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                 GANTI PASSWORD                   \n";
    cout << "==================================================\n";
    passwordLama = inputTeks("Password lama: ");
    if (passwordLama != passwordAdmin) {
        cout << "[ERROR] Password lama tidak benar.\n";
        return;
    }
    passwordBaru = inputTeks("Password baru: ");
    konfirmasi = inputTeks("Konfirmasi password baru: ");
    if (passwordBaru != konfirmasi) {
        cout << "[ERROR] Konfirmasi password tidak sama.\n";
        return;
    }
    if (passwordBaru.length() < 4) {
        cout << "[ERROR] Password minimal 4 karakter.\n";
        return;
    }
    passwordAdmin = passwordBaru;
    cout << "Password admin berhasil diperbarui.\n";
}

void aturWaktuSimulasi() {
    long long perubahanMenit;
    bersihkanLayar();
    cout << "==================================================\n";
    cout << "           PENGATURAN WAKTU SIMULASI              \n";
    cout << "==================================================\n";
    cout << "Fitur ini hanya mengubah waktu di dalam program.\n";
    cout << "Jam Windows tidak akan diubah.\n\n";
    cout << "Waktu program saat ini: " << formatWaktu(waktuSekarang()) << "\n";
    cout << "Masukkan menit positif untuk memajukan waktu.\n";
    cout << "Masukkan menit negatif untuk memundurkan waktu.\n";
    perubahanMenit = inputAngkaBertanda("Perubahan waktu (menit): ");
    offsetWaktuSimulasiDetik += perubahanMenit * 60;
    cout << "Waktu program setelah diubah: " << formatWaktu(waktuSekarang()) << "\n";
    cout << "Pengaturan waktu simulasi diterapkan.\n";
}

void dashboardAdmin() {
    int pilihan;
    if (!loginAdmin()) return;
    do {
        bersihkanLayar();
        cout << "==================================================\n";
        cout << "                  DASHBOARD ADMIN                 \n";
        cout << "==================================================\n";
        cout << "1. Menu Ganti Tarif Kendaraan\n";
        cout << "2. Informasi Keuangan\n";
        cout << "3. Ganti Password Admin\n";
        cout << "4. Pengaturan Waktu Simulasi (Pengujian)\n";
        cout << "0. Kembali ke Menu Utama\n\n";
        pilihan = (int)inputAngka("Pilih menu admin: ");
        switch (pilihan) {
            case 1:
                menuGantiTarif();
                break;
            case 2:
                tampilkanInformasiKeuangan();
                jeda();
                break;
            case 3:
                gantiPasswordAdmin();
                jeda();
                break;
            case 4:
                aturWaktuSimulasi();
                jeda();
                break;
            case 0:
                break;
            default:
                cout << "Pilihan menu admin tidak tersedia.\n";
                jeda();
        }
    } while (pilihan != 0);
}
