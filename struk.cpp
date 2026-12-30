// FILE: struk.cpp
// Tugas: Membuat struk transaksi dalam format PDF (ukuran struk)

#include <stdlib.h>
#include <sstream>

// Fungsi membuat PDF ukuran struk menggunakan Microsoft Edge (headless)
// Cocok dijalankan di Windows. File PDF disimpan di folder yang sama dengan program.
void buatPDF(string namaFile, string isiStruk) {
    string struk;
    string perintah;

    // Mengatur ukuran struk (80mm x 120mm) dan margin
    struk = "<style>@page{size:80mm 120mm;margin:5mm;} body{font-family:monospace;font-size:11px;}</style>";
    struk += "<pre>" + isiStruk + "</pre>";

    // Perintah memanggil Microsoft Edge dalam mode headless untuk cetak ke PDF
    perintah = "\"\"C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe\" "
               "--headless "
               "--user-data-dir=\"%TEMP%\\EdgePDF\" "
               "--no-pdf-header-footer "
               "--print-to-pdf=\"%CD%\\" + namaFile + "\" "
               "\"data:text/html," + struk + "\""
               " >nul 2>&1\"";

    int status = system(perintah.c_str());

    if (status == 0) {
        cout << "\n>>> Struk PDF berhasil dibuat!" << endl;
        cout << ">>> Nama file = " << namaFile << endl;
    } else {
        // Coba path Edge 64-bit jika path 32-bit gagal
        perintah = "\"\"C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe\" "
                   "--headless "
                   "--user-data-dir=\"%TEMP%\\EdgePDF\" "
                   "--no-pdf-header-footer "
                   "--print-to-pdf=\"%CD%\\" + namaFile + "\" "
                   "\"data:text/html," + struk + "\""
                   " >nul 2>&1\"";
        status = system(perintah.c_str());
        if (status == 0) {
            cout << "\n>>> Struk PDF berhasil dibuat!" << endl;
            cout << ">>> Nama file = " << namaFile << endl;
        } else {
            cout << "\n>>> Gagal membuat PDF. Pastikan Microsoft Edge terinstall." << endl;
            cout << ">>> (Fitur struk tetap menampilkan hasil di layar)" << endl;
        }
    }
}

// Membuat nama file struk unik sederhana berdasarkan jenis + rekening
string buatNamaFileStruk(string jenis, string noRek) {
    // Contoh: struk_SETOR_1001.pdf
    return "struk_" + jenis + "_" + noRek + ".pdf";
}

// Menyiapkan isi struk untuk SETOR TUNAI
void cetakStrukSetor(int indeks, double nominal) {
    stringstream ss;
    ss << "==============================<br>";
    ss << "      STRUK SETOR TUNAI<br>";
    ss << "         ATM BANK<br>";
    ss << "==============================<br>";
    ss << "Nama        : " << nama[indeks] << "<br>";
    ss << "No. Rekening: " << rekening[indeks] << "<br>";
    ss << "------------------------------<br>";
    ss << "Jenis       : SETOR TUNAI<br>";
    ss << "Nominal     : Rp" << nominal << "<br>";
    ss << "Saldo akhir : Rp" << saldo[indeks] << "<br>";
    ss << "==============================<br>";
    ss << "       TERIMA KASIH<br>";
    ss << "==============================";

    string namaFile = buatNamaFileStruk("SETOR", rekening[indeks]);
    buatPDF(namaFile, ss.str());
}

// Menyiapkan isi struk untuk TARIK TUNAI
void cetakStrukTarik(int indeks, double nominal) {
    stringstream ss;
    ss << "==============================<br>";
    ss << "      STRUK TARIK TUNAI<br>";
    ss << "         ATM BANK<br>";
    ss << "==============================<br>";
    ss << "Nama        : " << nama[indeks] << "<br>";
    ss << "No. Rekening: " << rekening[indeks] << "<br>";
    ss << "------------------------------<br>";
    ss << "Jenis       : TARIK TUNAI<br>";
    ss << "Nominal     : Rp" << nominal << "<br>";
    ss << "Saldo akhir : Rp" << saldo[indeks] << "<br>";
    ss << "==============================<br>";
    ss << "       TERIMA KASIH<br>";
    ss << "==============================";

    string namaFile = buatNamaFileStruk("TARIK", rekening[indeks]);
    buatPDF(namaFile, ss.str());
}

// Menyiapkan isi struk untuk TRANSFER
void cetakStrukTransfer(int indeksPengirim, int indeksPenerima, double nominal) {
    stringstream ss;
    ss << "==============================<br>";
    ss << "      STRUK TRANSFER<br>";
    ss << "         ATM BANK<br>";
    ss << "==============================<br>";
    ss << "Pengirim    : " << nama[indeksPengirim] << "<br>";
    ss << "No. Rek     : " << rekening[indeksPengirim] << "<br>";
    ss << "Penerima    : " << nama[indeksPenerima] << "<br>";
    ss << "No. Rek     : " << rekening[indeksPenerima] << "<br>";
    ss << "------------------------------<br>";
    ss << "Jenis       : TRANSFER<br>";
    ss << "Nominal     : Rp" << nominal << "<br>";
    ss << "Saldo Anda  : Rp" << saldo[indeksPengirim] << "<br>";
    ss << "==============================<br>";
    ss << "       TERIMA KASIH<br>";
    ss << "==============================";

    string namaFile = buatNamaFileStruk("TRANSFER", rekening[indeksPengirim]);
    buatPDF(namaFile, ss.str());
}
