# FinalProject-Daspro
Nama: Muhammad Afif Rahmani      NRP: 5025261170

Program berbasis bahasa C untuk mengelola daftar inventori toko bangunan ke dalam 5 kelompok (Semen, Cat, Keramik, Sanitasi, dan Elektronik) dengan penyimpanan file teks `inventory.txt`.

## Daftar file, fungsi masing-masing file, dan format isi file data
- `main.c`: Kode sumber utama (struct, file handling, validasi input, navigasi menu, dan CRUD).
- `inventory.txt`: File penyimpanan data (otomatis dibuat jika belum ada).
- `main.exe`: File executable hasil kompilasi.
- `README.md`: Penjelasan aplikasi.

Format Data (`inventory.txt`):
Setiap baris berisi 1 barang dengan pemisah `|`:
```text
kelompok|nama|deskripsi|harga
```

dengan teks tidak boleh mengandung `|` dan harga harus berupa angka bulat tanpa titik atau koma.

## Cara Penggunaan
1. **Kompilasi:**
   ```bash
   gcc main.c -o main.exe
   ```
   *(Di Code::Blocks, tekan **F9**.)*
2. **Jalankan:** Pastikan `inventory.txt` berada di folder yang sama, lalu jalankan `main.exe`.
3. **Navigasi:** Gunakan panah **Atas/Bawah + Enter**, atau langsung tekan shortcut huruf:
   - `T`: Tambah data (input kelompok, nama, deskripsi, dan harga).
   - `U`: Ubah data (pilih nomor barang, lalu ubah nama, deskripsi, atau harga).
   - `H`: Hapus data (pilih nomor barang, konfirmasi `Y/N`).
   - `I`: Tampilkan data per kelompok dalam tabel.
   - `K`: Keluar dari aplikasi.
   - `ESC`: Batal dan kembali ke menu utama saat sedang mengisi input.
