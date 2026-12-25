#include <iostream>
#include <ctime>

using namespace std;

void prosesPembayaranKeluar(int indeks, bool karcisHilang) {
    time_t waktuKeluar = waktuSekarang();
    long long durasiDetik = (long long)difftime(waktuKeluar, waktuMasukParkir[indeks]);
    long long jamDihitung;
    long long tarif = tarifKunciParkir[indeks];
    long long biayaParkir;
    long long denda = karcisHilang ? dendaKarcisHilang : 0;
    long long totalTagihan;
    long long jumlahPembayaran = 0;
    long long pembayaranSekarang;

    if (durasiDetik < 0) durasiDetik = 0;
    jamDihitung = (durasiDetik + 3599) / 3600;
    if (jamDihitung < 1) jamDihitung = 1;
    biayaParkir = jamDihitung * tarif;
    totalTagihan = biayaParkir + denda;

    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                  DETAIL TAGIHAN                  \n";
    cout << "==================================================\n";
    cout << "Kode Tiket          : " << kodeTiketParkir[indeks] << "\n";
    cout << "Nomor Polisi        : " << nopolParkir[indeks] << "\n";
    cout << "Jenis Kendaraan     : " << (jenisParkir[indeks] == 1 ? "Motor" : "Mobil") << "\n";
    cout << "Waktu Masuk         : " << formatWaktu(waktuMasukParkir[indeks]) << "\n";
    cout << "Waktu Keluar        : " << formatWaktu(waktuKeluar) << "\n";
    cout << "Tarif per Jam       : " << formatRupiah(tarif) << "\n";
    cout << "Biaya Parkir        : " << formatRupiah(biayaParkir) << "\n";
    cout << "Denda Karcis Hilang : " << formatRupiah(denda) << "\n";
    cout << "TOTAL TAGIHAN       : " << formatRupiah(totalTagihan) << "\n";
    cout << "==================================================\n";

    while (jumlahPembayaran < totalTagihan) {
        cout << "Kekurangan pembayaran: " << formatRupiah(totalTagihan - jumlahPembayaran) << "\n";
        pembayaranSekarang = inputAngka("Input pembayaran: Rp");
        jumlahPembayaran += pembayaranSekarang;
        if (jumlahPembayaran < totalTagihan) {
            cout << "[PEMBAYARAN BELUM CUKUP] Silakan bayar kekurangannya.\n";
        }
    }

    if (jumlahDataTransaksi < MAKS_TRANSAKSI) {
        transaksiNopol[jumlahDataTransaksi] = nopolParkir[indeks];
        transaksiKodeTiket[jumlahDataTransaksi] = kodeTiketParkir[indeks];
        transaksiWaktuMasuk[jumlahDataTransaksi] = waktuMasukParkir[indeks];
        transaksiJenis[jumlahDataTransaksi] = jenisParkir[indeks];
        transaksiTarifPerJam[jumlahDataTransaksi] = tarif;
        transaksiBiayaParkir[jumlahDataTransaksi] = biayaParkir;
        transaksiDendaKarcis[jumlahDataTransaksi] = denda;
        transaksiTotal[jumlahDataTransaksi] = totalTagihan;
        transaksiKarcisHilang[jumlahDataTransaksi] = karcisHilang;
        transaksiWaktuKeluar[jumlahDataTransaksi] = waktuKeluar;
        jumlahDataTransaksi++;
    }

    statusParkirAktif[indeks] = false;
    statusParkirLunas[indeks] = true;

    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                 STRUK PARKIR KELUAR              \n";
    cout << "==================================================\n";
    cout << "Kode Tiket          : " << kodeTiketParkir[indeks] << "\n";
    cout << "Nomor Polisi        : " << nopolParkir[indeks] << "\n";
    cout << "Jenis Kendaraan     : " << (jenisParkir[indeks] == 1 ? "Motor" : "Mobil") << "\n";
    cout << "Waktu Masuk         : " << formatWaktu(waktuMasukParkir[indeks]) << "\n";
    cout << "Waktu Keluar        : " << formatWaktu(waktuKeluar) << "\n";
    cout << "Biaya Parkir        : " << formatRupiah(biayaParkir) << "\n";
    cout << "Denda Karcis Hilang : " << formatRupiah(denda) << "\n";
    cout << "Total Tagihan       : " << formatRupiah(totalTagihan) << "\n";
    cout << "Pembayaran          : " << formatRupiah(jumlahPembayaran) << "\n";
    cout << "Kembalian           : " << formatRupiah(jumlahPembayaran - totalTagihan) << "\n";
    cout << "Status              : LUNAS\n";
    cout << "==================================================\n";
}

void keluarDenganKarcis() {
    string kode;
    int indeks;

    bersihkanLayar();
    cout << "==================================================\n";
    cout << "              GERBANG KELUAR DENGAN KARCIS       \n";
    cout << "==================================================\n";
    kode = inputTeks("Input kode karcis: ");
    indeks = cariKendaraanTiket(kode);

    if (indeks == -1) {
        cout << "[ERROR] Kode karcis tidak ditemukan pada data gerbang masuk.\n";
        return;
    }
    if (!statusParkirAktif[indeks] || statusParkirLunas[indeks]) {
        cout << "[ERROR] Karcis sudah lunas atau sudah pernah digunakan.\n";
        return;
    }
    prosesPembayaranKeluar(indeks, false);
}

void keluarTanpaKarcis() {
    string nopol;
    int indeks;

    bersihkanLayar();
    cout << "==================================================\n";
    cout << "             GERBANG KELUAR KARCIS HILANG        \n";
    cout << "==================================================\n";
    nopol = normalisasiNopol(inputTeks("Input nomor polisi: "));

    if (!validasiNopolIndonesia(nopol)) {
        cout << "[ERROR] Format atau kode wilayah pelat nomor tidak dikenali.\n";
        return;
    }
    indeks = cariKendaraanAktifNopol(nopol);
    if (indeks == -1) {
        cout << "[ERROR] Nomor polisi tidak ditemukan pada data masuk aktif.\n";
        return;
    }
    cout << "[VALID] Data kendaraan ditemukan dari gerbang masuk.\n";
    cout << "Nomor Polisi        : " << nopolParkir[indeks] << "\n";
    cout << "Jenis Kendaraan     : " << (jenisParkir[indeks] == 1 ? "Motor" : "Mobil") << "\n";
    cout << "Denda Karcis Hilang : " << formatRupiah(dendaKarcisHilang) << "\n";
    prosesPembayaranKeluar(indeks, true);
}

void gerbangKeluar() {
    int pilihan;
    bersihkanLayar();
    cout << "==================================================\n";
    cout << "                 PILIH LAYANAN KELUAR             \n";
    cout << "==================================================\n";
    cout << "1. Gerbang Keluar dengan Karcis\n";
    cout << "2. Gerbang Keluar (Karcis Hilang)\n";
    cout << "0. Kembali ke Menu Utama\n\n";
    pilihan = (int)inputAngka("Pilih menu: ");

    switch (pilihan) {
        case 1:
            keluarDenganKarcis();
            break;
        case 2:
            keluarTanpaKarcis();
            break;
        case 0:
            break;
        default:
            cout << "Pilihan layanan keluar tidak tersedia.\n";
    }
}
