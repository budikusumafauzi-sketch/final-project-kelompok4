
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>

void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void jeda() {
    string sementara;
    cout << "\nTekan ENTER untuk kembali ke menu utama...";
    getline(cin, sementara);
}

string inputTeks(string pesan) {
    string teks;
    while (true) {
        cout << pesan;
        getline(cin, teks);
        if (teks.find_first_not_of(" \t\r\n") != string::npos) return teks;
        cout << "Input tidak boleh kosong.\n";
    }
}

long long inputAngka(string pesan) {
    string baris;
    long long angka;
    char sisa;
    while (true) {
        cout << pesan;
        getline(cin, baris);
        stringstream aliran(baris);
        if ((aliran >> angka) && !(aliran >> sisa) && angka >= 0) return angka;
        cout << "Input harus berupa angka nol atau lebih.\n";
    }
}

long long inputAngkaBertanda(string pesan) {
    string baris;
    long long angka;
    char sisa;
    while (true) {
        cout << pesan;
        getline(cin, baris);
        stringstream aliran(baris);
        if ((aliran >> angka) && !(aliran >> sisa)) return angka;
        cout << "Input harus berupa bilangan bulat, boleh positif atau negatif.\n";
    }
}

string normalisasiNopol(string teks) {
    string hasil = "";
    int i;
    for (i = 0; i < (int)teks.length(); i++) {
        unsigned char karakter = (unsigned char)teks[i];
        if (isspace(karakter) || karakter == '-') continue;
        hasil += (char)toupper(karakter);
    }
    return hasil;
}

bool validasiNopolIndonesia(string nopol) {
    const char* daftarKode[] = {
        "A", "B", "D", "E", "F", "G", "H", "K", "L", "M", "N", "P", "R", "S", "T", "W", "Z",
        "AA", "AB", "AD", "AE", "AG", "BA", "BB", "BD", "BE", "BG", "BH", "BK", "BL", "BM", "BN", "BP",
        "DA", "DB", "DC", "DD", "DE", "DG", "DH", "DK", "DL", "DM", "DN", "DP", "DR", "DT", "DW",
        "EA", "EB", "ED", "KB", "KH", "KT", "KU", "PA", "PB", "PS", "PT", "PY"
    };
    int jumlahKode = sizeof(daftarKode) / sizeof(daftarKode[0]);
    int i = 0;
    int jumlahHurufDepan = 0;
    int jumlahAngka = 0;
    int jumlahHurufAkhir = 0;
    int k;
    bool kodeDitemukan = false;
    string kodeWilayah;

    while (i < (int)nopol.length() && isalpha((unsigned char)nopol[i]) && jumlahHurufDepan < 2) {
        jumlahHurufDepan++;
        i++;
    }
    if (jumlahHurufDepan < 1) return false;
    kodeWilayah = nopol.substr(0, jumlahHurufDepan);

    for (k = 0; k < jumlahKode; k++) {
        if (kodeWilayah == daftarKode[k]) {
            kodeDitemukan = true;
            break;
        }
    }
    if (!kodeDitemukan) return false;

    while (i < (int)nopol.length() && isdigit((unsigned char)nopol[i])) {
        jumlahAngka++;
        i++;
    }
    if (jumlahAngka < 1 || jumlahAngka > 4) return false;

    while (i < (int)nopol.length() && isalpha((unsigned char)nopol[i])) {
        jumlahHurufAkhir++;
        i++;
    }
    if (jumlahHurufAkhir < 1 || jumlahHurufAkhir > 3) return false;
    if (i != (int)nopol.length()) return false;
    return true;
}

string formatRupiah(long long angka) {
    string nilai;
    string hasil = "";
    stringstream aliran;
    int hitung = 0;
    int i;
    aliran << angka;
    nilai = aliran.str();
    for (i = (int)nilai.length() - 1; i >= 0; i--) {
        hasil = nilai[i] + hasil;
        hitung++;
        if (hitung == 3 && i > 0) {
            hasil = "." + hasil;
            hitung = 0;
        }
    }
    return "Rp" + hasil;
}

string formatWaktu(time_t waktu) {
    tm* informasi = localtime(&waktu);
    char buffer[40];
    if (informasi == NULL) return "Waktu tidak tersedia";
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", informasi);
    return string(buffer);
}

time_t waktuSekarang() {
    return time(NULL) + offsetWaktuSimulasiDetik;
}

string buatKodeTiket() {
    stringstream aliran;
    aliran << "TK" << setw(4) << setfill('0') << nomorTiketBerikutnya;
    nomorTiketBerikutnya++;
    return aliran.str();
}

long long ambilTarif(int jenis) {
    if (jenis == 1) return tarifMotor;
    return tarifMobil;
}

int cariKendaraanAktifNopol(string nopol) {
    int i;
    for (i = jumlahDataKendaraan - 1; i >= 0; i--) {
        if (nopolParkir[i] == nopol && statusParkirAktif[i] && !statusParkirLunas[i]) return i;
    }
    return -1;
}

int cariKendaraanTiket(string kode) {
    int i;
    for (i = jumlahDataKendaraan - 1; i >= 0; i--) {
        if (kodeTiketParkir[i] == kode) return i;
    }
    return -1;
}

bool tanyaUlang(string pesan) {
    long long pilihan;
    while (true) {
        pilihan = inputAngka(pesan);
        if (pilihan == 1) return true;
        if (pilihan == 0) return false;
        cout << "Pilihan hanya 1 atau 0.\n";
    }
}
