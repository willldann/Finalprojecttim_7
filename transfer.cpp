// FILE: transfer.cpp
// Tugas: Transfer antar rekening

void transfer(int indeks) {
    string noTujuan;
    double nominal;

    cout << "\n=== TRANSFER ===" << endl;
    cout << "Nomor rekening tujuan: ";
    cin >> noTujuan;

    int tujuan = cariRekening(noTujuan);

    if (tujuan == -1) {
        cout << "Rekening tujuan tidak ditemukan!" << endl;
        return;
    }

    if (tujuan == indeks) {
        cout << "Tidak bisa transfer ke rekening sendiri!" << endl;
        return;
    }

    cout << "Nama penerima : " << nama[tujuan] << endl;
    cout << "Nominal transfer: Rp";
    cin >> nominal;

    // Validasi nominal
    if (nominal <= 0) {
        cout << "Nominal harus lebih dari 0!" << endl;
    } else if (nominal > saldo[indeks]) {
        cout << "Saldo tidak mencukupi!" << endl;
    } else {
        // Proses transfer
        saldo[indeks] = saldo[indeks] - nominal;     // saldo pengirim berkurang
        saldo[tujuan] = saldo[tujuan] + nominal;     // saldo penerima bertambah

        // Catat riwayat untuk pengirim
        tambahRiwayat(rekening[indeks], "TRANSFER KELUAR", nominal, saldo[indeks]);

        // Catat riwayat untuk penerima
        tambahRiwayat(rekening[tujuan], "TRANSFER MASUK", nominal, saldo[tujuan]);

        cout << "Transfer berhasil!" << endl;
        cout << "Sisa saldo Anda: Rp" << saldo[indeks] << endl;

        // Cetak struk PDF
        cetakStrukTransfer(indeks, tujuan, nominal);
    }
}
