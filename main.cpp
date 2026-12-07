#include <windows.h>
#include <string>
#include <sstream>
using namespace std;

HWND hNama, hUmur, hTujuan, hJumlah, hHasil;

int totalPendapatan = 0;
int jumlahTransaksi = 0;

string tujuanBus[] = {
    "Malang - Surabaya",
    "Malang - Pasuruan",
    "Malang - Jombang"
};

int hargaBus[] = {35000, 20000, 25000};

void tampilkan(HWND hwnd, string pesan) {
    SetWindowTextA(hwnd, pesan.c_str());
}

void pesanTiket() {
    char nama[100], umurText[20], jumlahText[20];

    GetWindowTextA(hNama, nama, 100);
    GetWindowTextA(hUmur, umurText, 20);
    GetWindowTextA(hJumlah, jumlahText, 20);

    if (strlen(nama) == 0 ||
        strlen(umurText) == 0 ||
        strlen(jumlahText) == 0) {
        MessageBoxA(NULL, "Lengkapi semua data!",
                    "Peringatan", MB_OK);
        return;
    }

    int umur = atoi(umurText);
    int jumlah = atoi(jumlahText);
    int pilihan = (int)SendMessageA(
        hTujuan, CB_GETCURSEL, 0, 0);

    if (pilihan == CB_ERR || umur < 0 || jumlah <= 0) {
        MessageBoxA(NULL, "Data tidak valid!",
                    "Peringatan", MB_OK);
        return;
    }

    int harga = hargaBus[pilihan];

    int total = harga * jumlah;

    int diskon = 0;

    if (umur < 5 || umur > 50) {
        diskon = total / 2;
    }

    int bayar = total - diskon;

    totalPendapatan += bayar;
    jumlahTransaksi++;

    stringstream ss;

    ss << "STRUK PEMESANAN TIKET\n";
    ss << "============================\n";
    ss << "Nama penumpang : " << nama << "\n";
    ss << "Umur           : " << umur << " tahun\n";
    ss << "Tujuan         : " << tujuanBus[pilihan] << "\n";
    ss << "Harga tiket    : Rp " << harga << "\n";
    ss << "Jumlah tiket   : " << jumlah << "\n";
    ss << "Total          : Rp " << total << "\n";
    ss << "Diskon         : Rp " << diskon << "\n";
    ss << "Total bayar    : Rp " << bayar << "\n";
    ss << "============================\n";

    ss << "\nTransaksi ke: " << jumlahTransaksi;
    ss << "\nTotal pendapatan: Rp " << totalPendapatan;

    tampilkan(hHasil, ss.str());
}

LRESULT CALLBACK WindowProcedure(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {

    switch (msg) {

    case WM_CREATE:

        CreateWindowA("STATIC", "PEMESANAN TIKET BUS",
            WS_VISIBLE | WS_CHILD,
            130, 20, 250, 30, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Nama Penumpang:",
            WS_VISIBLE | WS_CHILD,
            30, 70, 120, 25, hwnd, NULL, NULL, NULL);

        hNama = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER,
            160, 70, 220, 25, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Umur:",
            WS_VISIBLE | WS_CHILD,
            30, 110, 120, 25, hwnd, NULL, NULL, NULL);

        hUmur = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER,
            160, 110, 220, 25, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Tujuan:",
            WS_VISIBLE | WS_CHILD,
            30, 150, 120, 25, hwnd, NULL, NULL, NULL);

        hTujuan = CreateWindowA("COMBOBOX", "",
            WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
            160, 150, 220, 100, hwnd, NULL, NULL, NULL);

        for (int i = 0; i < 3; i++) {
            SendMessageA(hTujuan, CB_ADDSTRING, 0,
                (LPARAM)tujuanBus[i].c_str());
        }

        SendMessageA(hTujuan, CB_SETCURSEL, 0, 0);

        CreateWindowA("STATIC", "Jumlah Tiket:",
            WS_VISIBLE | WS_CHILD,
            30, 190, 120, 25, hwnd, NULL, NULL, NULL);

        hJumlah = CreateWindowA("EDIT", "1",
            WS_VISIBLE | WS_CHILD | WS_BORDER,
            160, 190, 220, 25, hwnd, NULL, NULL, NULL);

        CreateWindowA("BUTTON", "PESAN TIKET",
            WS_VISIBLE | WS_CHILD,
            130, 235, 150, 35,
            hwnd, (HMENU)1, NULL, NULL);

        hHasil = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER |
            ES_MULTILINE | ES_READONLY | WS_VSCROLL,
            30, 290, 400, 230,
            hwnd, NULL, NULL, NULL);

        break;

    case WM_COMMAND:

        if (LOWORD(wp) == 1) {
            pesanTiket();
        }

        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcA(hwnd, msg, wp, lp);
    }

    return 0;
}

int WINAPI WinMain(
    HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInst;
    wc.lpszClassName = "AplikasiBus";

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "AplikasiBus",
        "Program Pemesanan Tiket Bus",
        WS_OVERLAPPEDWINDOW,
        200, 100, 480, 600,
        NULL, NULL, hInst, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};

    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}
