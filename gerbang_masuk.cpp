#include <iostream>
#include <ctime>

using namespace std;

void gerbangMasuk() {
    int pilihanJenis;
    string nopol;
    string kode;
    int indeks;

    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                  GERBANG MASUK                   \n";
    cout << "==================================================\n";
    cout << "1. Motor - " << formatRupiah(tarifMotor) << " / jam\n";
    cout << "2. Mobil - " << formatRupiah(tarifMobil) << " / jam\n";
    cout << "0. Kembali ke Menu Utama\n\n";
    pilihanJenis = (int)inputAngka("Pilih jenis kendaraan: ");

    if (pilihanJenis == 0) return;
    while (pilihanJenis != 1 && pilihanJenis != 2) {
        cout << "Pilihan jenis kendaraan tidak tersedia.\n";
        pilihanJenis = (int)inputAngka("Pilih 1 Motor, 2 Mobil, atau 0 Kembali: ");
        if (pilihanJenis == 0) return;
    }

    while (true) {
        nopol = normalisasiNopol(inputTeks("Masukkan nomor polisi: "));
        if (!validasiNopolIndonesia(nopol)) {
            cout << "[ERROR] Format atau kode wilayah pelat nomor tidak dikenali.\n";
            cout << "Contoh umum: AB 1234 CD, AD 1234 EF, B 1234 XYZ.\n";
            if (tanyaUlang("Input ulang nomor polisi? (1=Ya, 0=Batal): ")) continue;
            return;
        }

        indeks = cariKendaraanAktifNopol(nopol);
        if (indeks != -1) {
            cout << "[ERROR] Kendaraan ini masih tercatat berada di area parkir.\n";
            if (tanyaUlang("Input nomor polisi lain? (1=Ya, 0=Batal): ")) continue;
            return;
        }
        break;
    }

    if (jumlahDataKendaraan >= MAKS_KENDARAAN) {
        cout << "[ERROR] Kapasitas data kendaraan penuh.\n";
        return;
    }

    kode = buatKodeTiket();
    nopolParkir[jumlahDataKendaraan] = nopol;
    kodeTiketParkir[jumlahDataKendaraan] = kode;
    jenisParkir[jumlahDataKendaraan] = pilihanJenis;
    tarifKunciParkir[jumlahDataKendaraan] = ambilTarif(pilihanJenis);
    waktuMasukParkir[jumlahDataKendaraan] = waktuSekarang();
    statusParkirAktif[jumlahDataKendaraan] = true;
    statusParkirLunas[jumlahDataKendaraan] = false;
    jumlahDataKendaraan++;

    indeks = jumlahDataKendaraan - 1;
    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                 STRUK PARKIR MASUK              \n";
    cout << "==================================================\n";
    cout << "Kode Tiket       : " << kodeTiketParkir[indeks] << "\n";
    cout << "Nomor Polisi     : " << nopolParkir[indeks] << "\n";
    cout << "Jenis Kendaraan  : " << (jenisParkir[indeks] == 1 ? "Motor" : "Mobil") << "\n";
    cout << "Waktu Masuk      : " << formatWaktu(waktuMasukParkir[indeks]) << "\n";
    cout << "Tarif per Jam    : " << formatRupiah(tarifKunciParkir[indeks]) << "\n";
    cout << "==================================================\n";
    cout << "Simpan kode tiket untuk proses keluar.\n";
}
