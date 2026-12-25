SMART PARKING SYSTEM - VERSI TANPA HEADER (.h)

STRUKTUR FILE
- main.cpp              : file utama yang dijalankan dengan Code Runner
- data.cpp              : deklarasi dan penyimpanan data global dalam array
- util.cpp              : function input, validasi, pencarian, format rupiah/waktu, clear screen
- gerbang_masuk.cpp     : fitur pendaftaran kendaraan dan cetak tiket masuk
- gerbang_keluar.cpp    : fitur keluar dengan karcis dan karcis hilang, pembayaran dan struk
- admin.cpp             : login admin, ganti tarif, informasi keuangan, ganti password, simulasi waktu

CARA MENJALANKAN DENGAN CODE RUNNER
1. Ekstrak seluruh ZIP ke sebuah folder biasa.
2. Buka folder hasil ekstrak melalui VS Code (File > Open Folder).
3. Pastikan keenam file .cpp berada dalam satu folder yang sama.
4. Buka main.cpp.
5. Aktifkan Settings > cari 'Code Runner: Run In Terminal' > centang.
6. Tekan Ctrl+Alt+N atau klik Run Code.
7. Jalankan HANYA main.cpp.

PENTING UNTUK CODE RUNNER
main.cpp meng-include lima file implementasi .cpp secara langsung. Karena itu Code Runner cukup mengompilasi main.cpp. Jangan menjalankan file modul satu per satu dan jangan mengompilasi semua file .cpp sekaligus, karena akan menyebabkan definisi ganda.

Jika ingin kompilasi manual di terminal, jalankan dari folder proyek:
g++ -std=c++98 main.cpp -o smart_parking_system
.\smart_parking_system.exe

KONFIGURASI AWAL
Password admin awal : admin123
Tarif motor         : Rp2.000 per jam
Tarif mobil         : Rp5.000 per jam
Denda karcis hilang : Rp5.000
Kapasitas kendaraan : 500 data
Kapasitas transaksi : 500 data

PENYIMPANAN DATA
Tidak menggunakan database SQL atau file database. Data kendaraan, kode tiket, waktu masuk, status parkir, dan transaksi disimpan dalam array global yang didefinisikan di data.cpp. Data berada di RAM dan akan hilang ketika program ditutup.

PENGUJIAN DURASI PARKIR
1. Jalankan program dan masuk ke Dashboard Admin (menu 3).
2. Masukkan password admin: admin123.
3. Pilih menu 4, Pengaturan Waktu Simulasi.
4. Masukkan jumlah menit positif untuk memajukan waktu simulasi.
5. Kembali ke menu utama, daftarkan kendaraan masuk, lalu majukan waktu simulasi lagi sebelum kendaraan keluar.
6. Proses keluar menghitung biaya berdasarkan waktu masuk dan waktu keluar simulasi.

Catatan: pengaturan waktu simulasi mengubah jam internal program, bukan jam Windows. Waktu tagihan dihitung berdasarkan pembulatan ke atas per jam dengan minimal satu jam. Kolom durasi dan jam tagihan tidak ditampilkan pada struk.

VALIDASI NOPOL
Program memeriksa pola umum nomor polisi Indonesia dan kode wilayah depan yang didaftarkan di dalam fungsi validasiNopolIndonesia pada util.cpp. Validasi ini bukan pemeriksaan keaslian atau status registrasi kendaraan di database kepolisian.


==================================================
FITUR REVISI: HISTORI DAN ANALISIS JAM KERAMAIAN
==================================================

1. HISTORI PENGUNJUNG YANG SUDAH KELUAR
   - Buka Dashboard Admin > Informasi Keuangan.
   - Bagian HISTORI PENGUNJUNG YANG SUDAH KELUAR menampilkan nomor polisi,
     jenis kendaraan, waktu masuk, waktu keluar, kode tiket, dan total pembayaran.
   - Waktu keluar direkam saat pembayaran diselesaikan dan menggunakan
     waktu program (termasuk offset waktu simulasi jika diaktifkan).
   - Histori hanya mencatat transaksi keluar yang berhasil diselesaikan.

2. ANALISIS JAM KERAMAIAN
   - Bagian ANALISIS JAM KERAMAIAN PARKIR menampilkan rata-rata waktu
     kedatangan, rentang jam paling ramai, jumlah kendaraan pada jam tersebut,
     dan jumlah kedatangan pada setiap jam yang memiliki data.
   - Analisis menggunakan waktu masuk semua kendaraan yang tercatat,
     baik yang masih parkir maupun yang sudah keluar.
   - Rata-rata waktu dihitung sebagai rata-rata melingkar agar data sekitar
     tengah malam (misalnya 23:00 dan 01:00) tidak menghasilkan rata-rata
     keliru sekitar tengah hari.
   - Jam paling ramai dihitung dari jumlah kendaraan yang masuk pada
     masing-masing rentang satu jam.

3. BATASAN PENYIMPANAN
   - Program tidak menggunakan database atau file penyimpanan permanen.
   - Data kendaraan dan histori disimpan dalam array di RAM.
   - Data akan terhapus ketika program ditutup.
   - Histori dan analisis hanya mencerminkan data sejak program dijalankan.
   - Kapasitas data kendaraan dan transaksi mengikuti konstanta pada data.cpp.

4. CARA MENJALANKAN
   - Ekstrak seluruh isi ZIP ke folder.
   - Buka folder tersebut di VS Code.
   - Pastikan Code Runner dijalankan di Terminal.
   - Buka main.cpp lalu tekan Ctrl + Alt + N.
   - Jalankan hanya main.cpp. File .cpp lainnya di-include oleh main.cpp
     dan tidak dijalankan satu per satu.

5. FILE YANG DIPERBARUI PADA REVISI INI
   - data.cpp: menambah penyimpanan kode tiket dan waktu masuk pada histori transaksi.
   - gerbang_keluar.cpp: merekam kode tiket serta waktu masuk saat transaksi keluar.
   - admin.cpp: menampilkan histori pengunjung dan analisis jam keramaian.


==================================================
FITUR REVISI: TARIF TERKUNCI SAAT KENDARAAN MASUK
==================================================

1. Saat kendaraan masuk, program menyalin tarif yang berlaku saat itu ke
   array tarifKunciParkir[] pada data.cpp.
2. Tarif yang tersimpan tidak berubah ketika admin mengubah tarif motor atau mobil.
3. Gerbang keluar dengan karcis dan gerbang keluar karcis hilang sama-sama
   membaca tarif dari tarifKunciParkir[index], bukan dari tarif admin terbaru.
4. Transaksi selesai juga menyimpan nilai tarif per jam pada
   transaksiTarifPerJam[] sehingga histori menunjukkan tarif yang benar-benar dipakai.

CONTOH:
- Motor A masuk saat tarif Rp2.000/jam, tarif tersebut dikunci pada data Motor A.
- Admin mengubah tarif motor menjadi Rp10.000/jam.
- Motor A tetap dihitung Rp2.000/jam saat keluar.
- Motor B yang masuk setelah perubahan akan menyimpan tarif Rp10.000/jam.

File yang diperbarui: data.cpp, gerbang_masuk.cpp, gerbang_keluar.cpp, admin.cpp.
File utama tetap main.cpp. Jalankan hanya main.cpp dengan Code Runner.
