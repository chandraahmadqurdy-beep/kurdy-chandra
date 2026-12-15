#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>

// Petunjuk Kompilasi untuk Dev-C++ / GCC / Visual Studio:
// Tambahkan flag linker: -mwindows -lcomctl32 -lgdi32

#define IDC_MENU_LIST         101
#define IDC_CATEGORY_COMBO    102
#define IDC_SEARCH_EDIT       103
#define IDC_QTY_EDIT          104
#define IDC_ADD_BTN           105
#define IDC_CART_LIST         106
#define IDC_QTY_PLUS_BTN      107
#define IDC_QTY_MINUS_BTN     108
#define IDC_REMOVE_BTN        109
#define IDC_CLEAR_CART_BTN    110
#define IDC_CUSTOMER_EDIT     111
#define IDC_ORDER_TYPE_COMBO  112
#define IDC_PAY_METHOD_COMBO  113
#define IDC_CASH_EDIT         114
#define IDC_QUICK_EXACT_BTN   115
#define IDC_QUICK_20K_BTN     116
#define IDC_QUICK_50K_BTN     117
#define IDC_QUICK_100K_BTN    118
#define IDC_PROMO_EDIT        119
#define IDC_APPLY_PROMO_BTN   120
#define IDC_PAY_BTN           121
#define IDC_RESET_BTN         122
#define IDC_RECEIPT_EDIT      123
#define IDC_NEW_NAME_EDIT     124
#define IDC_NEW_PRICE_EDIT    125
#define IDC_NEW_CAT_COMBO     126
#define IDC_ADD_NEW_MENU_BTN  127
#define IDC_SHOW_HISTORY_BTN  128

// Static Text Identifiers for Custom Color Painting
#define IDC_FINAL_TEXT_LABEL  201
#define IDC_STAT_REVENUE_LBL  202
#define IDC_STAT_COUNT_LBL    203
#define IDC_CHANGE_TEXT_LBL   204

struct MenuItem {
    int id;
    std::wstring name;
    std::wstring category;
    double price;

    MenuItem(int i, const wchar_t* n, const wchar_t* c, double p)
        : id(i), name(n), category(c), price(p) {}
};

struct CartItem {
    int menuId;
    std::wstring name;
    double price;
    int qty;
    double subtotal;

    CartItem(int id, const std::wstring& n, double p, int q)
        : menuId(id), name(n), price(p), qty(q), subtotal(p * q) {}
};

struct TransactionRecord {
    std::wstring id;
    std::wstring timestamp;
    std::wstring customer;
    std::wstring orderType;
    std::wstring payMethod;
    std::vector<CartItem> items;
    double subtotal;
    double discount;
    double grandTotal;
    double cashPaid;
    double change;
};

std::vector<MenuItem> g_menuList;
std::vector<MenuItem> g_filteredMenuList;
std::vector<CartItem> g_cart;
std::vector<TransactionRecord> g_history;
double g_promoDiscountPercent = 0.0;
double g_totalRevenueToday = 0.0;

// Handles Windows
HWND hMenuList, hCategoryCombo, hSearchEdit, hQtyEdit, hAddBtn;
HWND hCartList, hQtyPlusBtn, hQtyMinusBtn, hRemoveBtn, hClearCartBtn;
HWND hCustomerEdit, hOrderTypeCombo, hPayMethodCombo, hCashEdit;
HWND hQuickExactBtn, hQuick20kBtn, hQuick50kBtn, hQuick100kBtn;
HWND hPromoEdit, hApplyPromoBtn, hPayBtn, hResetBtn, hReceiptEdit;
HWND hNewNameEdit, hNewPriceEdit, hNewCatCombo, hAddNewMenuBtn, hShowHistoryBtn;
HWND hSubtotalText, hDiscText, hFinalText, hChangeText, hStatRevenueText, hStatCountText;

HFONT hFontTitle = NULL;
HFONT hFontSubTitle = NULL;
HFONT hFontHeader = NULL;
HFONT hFontBold = NULL;
HFONT hFontMain = NULL;
HFONT hFontMono = NULL;

// Pink & Blue Color Palette Brushes
HBRUSH hBrushBg = NULL;        // Dark Navy Slate Background (RGB 15, 23, 42)
HBRUSH hBrushCard = NULL;      // Slate Dark Card (RGB 30, 41, 59)
HBRUSH hBrushEditBg = NULL;    // Input Slate Dark (RGB 15, 23, 42)
HBRUSH hBrushPinkCard = NULL;  // Pink Highlight Accent (RGB 131, 24, 67)
HBRUSH hBrushBlueCard = NULL;  // Sky Blue Accent (RGB 12, 74, 110)

std::wstring formatRupiah(double amount) {
    long long val = static_cast<long long>(amount);
    std::wstring s = std::to_wstring(val);
    int n = s.length();
    for (int i = n - 3; i > 0; i -= 3) {
        s.insert(i, L".");
    }
    return L"Rp " + s;
}

void initMenuList() {
    if (!g_menuList.empty()) return;
    g_menuList.push_back(MenuItem(1, L"Nasi Goreng Spesial Pink", L"Makanan", 18000.0));
    g_menuList.push_back(MenuItem(2, L"Mie Ayam Bakso", L"Makanan", 15000.0));
    g_menuList.push_back(MenuItem(3, L"Ayam Geprek + Nasi", L"Makanan", 17000.0));
    g_menuList.push_back(MenuItem(4, L"Soto Ayam + Nasi", L"Makanan", 16000.0));
    g_menuList.push_back(MenuItem(5, L"Es Teh Manis Blue Ice", L"Minuman", 5000.0));
    g_menuList.push_back(MenuItem(6, L"Es Jeruk Peras Blue Wave", L"Minuman", 6000.0));
    g_menuList.push_back(MenuItem(7, L"Air Mineral 600ml", L"Minuman", 4000.0));
    g_menuList.push_back(MenuItem(8, L"Kentang Goreng Crispy", L"Camilan", 10000.0));
    g_menuList.push_back(MenuItem(9, L"Pisang Goreng Keju", L"Camilan", 12000.0));
}

std::wstring getCurrentTimestamp() {
    time_t t = time(0);
    tm* now = localtime(&t);
    wchar_t buf[64];
    wcsftime(buf, 64, L"%d/%m/%Y %H:%M:%S", now);
    return std::wstring(buf);
}

double calculateSubtotal() {
    double total = 0.0;
    for (size_t i = 0; i < g_cart.size(); ++i) {
        total += g_cart[i].subtotal;
    }
    return total;
}

double calculateDiscount(double subtotal) {
    double autoDisc = 0.0;
    if (subtotal >= 50000.0) {
        autoDisc = subtotal * 0.10; // Diskon Otomatis 10%
    }
    double promoDisc = subtotal * g_promoDiscountPercent;
    return autoDisc + promoDisc;
}

void updateSummaryUI() {
    double subtotal = calculateSubtotal();
    double disc = calculateDiscount(subtotal);
    double finalPay = subtotal - disc;
    if (finalPay < 0) finalPay = 0;

    SetWindowTextW(hSubtotalText, (L"Subtotal: " + formatRupiah(subtotal)).c_str());
    
    std::wstringstream ssDisc;
    ssDisc << L"Diskon Otomatis & Promo: - " << formatRupiah(disc);
    if (subtotal >= 50000.0) ssDisc << L" (Diskon 10% Aktif!)";
    SetWindowTextW(hDiscText, ssDisc.str().c_str());

    SetWindowTextW(hFinalText, (L"TOTAL BAYAR: " + formatRupiah(finalPay)).c_str());

    wchar_t cashBuf[32] = { 0 };
    GetWindowTextW(hCashEdit, cashBuf, 31);
    double cashPaid = _wtof(cashBuf);

    int payMethodIdx = (int)SendMessageW(hPayMethodCombo, CB_GETCURSEL, 0, 0);
    if (payMethodIdx == 1 || payMethodIdx == 2) {
        SetWindowTextW(hChangeText, L"Status: Lunas (Non-Tunai / QRIS)");
    } else {
        if (cashPaid == 0) {
            SetWindowTextW(hChangeText, L"Kembalian: Rp 0");
        } else if (cashPaid < finalPay) {
            SetWindowTextW(hChangeText, (L"Kurang: " + formatRupiah(finalPay - cashPaid)).c_str());
        } else {
            SetWindowTextW(hChangeText, (L"Kembalian: " + formatRupiah(cashPaid - finalPay)).c_str());
        }
    }

    SetWindowTextW(hStatRevenueText, (L"Total Omset: " + formatRupiah(g_totalRevenueToday)).c_str());
    SetWindowTextW(hStatCountText, (L"Transaksi: " + std::to_wstring(g_history.size()) + L" Order").c_str());
}

void filterAndRenderMenu() {
    SendMessageW(hMenuList, LB_RESETCONTENT, 0, 0);
    g_filteredMenuList.clear();

    wchar_t searchBuf[64] = { 0 };
    GetWindowTextW(hSearchEdit, searchBuf, 63);
    std::wstring searchKey = searchBuf;
    std::transform(searchKey.begin(), searchKey.end(), searchKey.begin(), ::tolower);

    int catIndex = (int)SendMessageW(hCategoryCombo, CB_GETCURSEL, 0, 0);
    std::wstring selectedCategory = L"Semua";
    if (catIndex == 1) selectedCategory = L"Makanan";
    else if (catIndex == 2) selectedCategory = L"Minuman";
    else if (catIndex == 3) selectedCategory = L"Camilan";

    for (size_t i = 0; i < g_menuList.size(); ++i) {
        const MenuItem& item = g_menuList[i];
        bool catMatch = (selectedCategory == L"Semua") || (item.category == selectedCategory);
        
        std::wstring nameLower = item.name;
        std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
        bool searchMatch = searchKey.empty() || (nameLower.find(searchKey) != std::wstring::npos);

        if (catMatch && searchMatch) {
            g_filteredMenuList.push_back(item);
            std::wstringstream ss;
            ss << L" [" << item.category << L"] " << item.name << L" -> " << formatRupiah(item.price);
            SendMessageW(hMenuList, LB_ADDSTRING, 0, (LPARAM)ss.str().c_str());
        }
    }
}

void updateCartListView() {
    SendMessageW(hCartList, LB_RESETCONTENT, 0, 0);
    for (size_t i = 0; i < g_cart.size(); ++i) {
        const CartItem& item = g_cart[i];
        std::wstringstream ss;
        ss << L" " << item.name << L" (x" << item.qty << L") = " << formatRupiah(item.subtotal);
        SendMessageW(hCartList, LB_ADDSTRING, 0, (LPARAM)ss.str().c_str());
    }
    updateSummaryUI();
}

void processAddItem() {
    int selIndex = (int)SendMessageW(hMenuList, LB_GETCURSEL, 0, 0);
    if (selIndex == LB_ERR || selIndex < 0 || selIndex >= (int)g_filteredMenuList.size()) {
        MessageBoxW(NULL, L"Silakan pilih item menu terlebih dahulu!", L"Peringatan", MB_OK | MB_ICONWARNING);
        return;
    }

    wchar_t qtyBuf[16] = { 0 };
    GetWindowTextW(hQtyEdit, qtyBuf, 15);
    int qty = _wtoi(qtyBuf);
    if (qty <= 0) {
        MessageBoxW(NULL, L"Porsi harus lebih dari 0!", L"Peringatan", MB_OK | MB_ICONWARNING);
        return;
    }

    const MenuItem& selectedMenu = g_filteredMenuList[selIndex];
    bool found = false;
    for (size_t i = 0; i < g_cart.size(); ++i) {
        if (g_cart[i].menuId == selectedMenu.id) {
            g_cart[i].qty += qty;
            g_cart[i].subtotal = g_cart[i].qty * g_cart[i].price;
            found = true;
            break;
        }
    }

    if (!found) {
        g_cart.push_back(CartItem(selectedMenu.id, selectedMenu.name, selectedMenu.price, qty));
    }

    updateCartListView();
    SetWindowTextW(hQtyEdit, L"1");
}

void processAdjustQty(int delta) {
    int selIndex = (int)SendMessageW(hCartList, LB_GETCURSEL, 0, 0);
    if (selIndex == LB_ERR || selIndex < 0 || selIndex >= (int)g_cart.size()) {
        MessageBoxW(NULL, L"Pilih item di keranjang!", L"Peringatan", MB_OK | MB_ICONWARNING);
        return;
    }

    g_cart[selIndex].qty += delta;
    if (g_cart[selIndex].qty <= 0) {
        g_cart.erase(g_cart.begin() + selIndex);
    } else {
        g_cart[selIndex].subtotal = g_cart[selIndex].qty * g_cart[selIndex].price;
    }
    updateCartListView();
}

void processRemoveItem() {
    int selIndex = (int)SendMessageW(hCartList, LB_GETCURSEL, 0, 0);
    if (selIndex == LB_ERR || selIndex < 0 || selIndex >= (int)g_cart.size()) {
        MessageBoxW(NULL, L"Pilih item di keranjang yang ingin dihapus!", L"Peringatan", MB_OK | MB_ICONWARNING);
        return;
    }
    g_cart.erase(g_cart.begin() + selIndex);
    updateCartListView();
}

void processClearCart() {
    if (g_cart.empty()) return;
    if (MessageBoxW(NULL, L"Kosongkan keranjang belanja?", L"Konfirmasi", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        g_cart.clear();
        updateCartListView();
    }
}

void processApplyPromo() {
    wchar_t promoBuf[32] = { 0 };
    GetWindowTextW(hPromoEdit, promoBuf, 31);
    std::wstring promo = promoBuf;

    if (promo == L"PINKBLUE" || promo == L"KANTIN10") {
        g_promoDiscountPercent = 0.10;
        MessageBoxW(NULL, L"Kode Promo Pink-Blue Aktif! Diskon 10% berhasil dipasang.", L"Promo Berhasil", MB_OK | MB_ICONINFORMATION);
    } else if (promo.empty()) {
        g_promoDiscountPercent = 0.0;
    } else {
        g_promoDiscountPercent = 0.0;
        MessageBoxW(NULL, L"Kode Promo Tidak Valid!", L"Error Promo", MB_OK | MB_ICONERROR);
    }
    updateSummaryUI();
}

void processAddNewMenu() {
    wchar_t nameBuf[64] = { 0 };
    wchar_t priceBuf[32] = { 0 };

    GetWindowTextW(hNewNameEdit, nameBuf, 63);
    GetWindowTextW(hNewPriceEdit, priceBuf, 31);

    std::wstring name = nameBuf;
    double price = _wtof(priceBuf);

    if (name.empty() || price <= 0) {
        MessageBoxW(NULL, L"Isi nama menu dan harga!", L"Peringatan", MB_OK | MB_ICONWARNING);
        return;
    }

    int catIdx = (int)SendMessageW(hNewCatCombo, CB_GETCURSEL, 0, 0);
    std::wstring category = L"Makanan";
    if (catIdx == 1) category = L"Minuman";
    else if (catIdx == 2) category = L"Camilan";

    int newId = static_cast<int>(g_menuList.size() + 1);
    g_menuList.push_back(MenuItem(newId, name, category, price));

    SetWindowTextW(hNewNameEdit, L"");
    SetWindowTextW(hNewPriceEdit, L"");

    filterAndRenderMenu();
    MessageBoxW(NULL, L"Menu Baru Berhasil Ditambahkan!", L"Sukses", MB_OK | MB_ICONINFORMATION);
}

void processPayment() {
    if (g_cart.empty()) {
        MessageBoxW(NULL, L"Keranjang belanja masih kosong!", L"Peringatan", MB_OK | MB_ICONWARNING);
        return;
    }

    double subtotal = calculateSubtotal();
    double disc = calculateDiscount(subtotal);
    double finalPay = subtotal - disc;

    wchar_t custBuf[64] = { 0 };
    GetWindowTextW(hCustomerEdit, custBuf, 63);
    std::wstring customerName = custBuf;
    if (customerName.empty()) customerName = L"Pelanggan Umum";

    wchar_t cashBuf[32] = { 0 };
    GetWindowTextW(hCashEdit, cashBuf, 31);
    double cashPaid = _wtof(cashBuf);

    int payMethodIdx = (int)SendMessageW(hPayMethodCombo, CB_GETCURSEL, 0, 0);
    std::wstring payMethodStr = L"Tunai";
    if (payMethodIdx == 1) payMethodStr = L"QRIS / E-Wallet";
    else if (payMethodIdx == 2) payMethodStr = L"Transfer Bank";

    int orderTypeIdx = (int)SendMessageW(hOrderTypeCombo, CB_GETCURSEL, 0, 0);
    std::wstring orderTypeStr = (orderTypeIdx == 1) ? L"Takeaway (Bungkus)" : L"Dine-in (Makan)";

    if (payMethodIdx == 0 && cashPaid < finalPay) {
        std::wstringstream ssError;
        ssError << L"Uang tunai kurang " << formatRupiah(finalPay - cashPaid) << L"!";
        MessageBoxW(NULL, ssError.str().c_str(), L"Pembayaran Gagal", MB_OK | MB_ICONERROR);
        return;
    }

    if (payMethodIdx != 0) {
        cashPaid = finalPay;
    }

    double change = cashPaid - finalPay;

    time_t t = time(0);
    std::wstring txId = L"KS-" + std::to_wstring(t).substr(4);
    std::wstring timestamp = getCurrentTimestamp();

    TransactionRecord record;
    record.id = txId;
    record.timestamp = timestamp;
    record.customer = customerName;
    record.orderType = orderTypeStr;
    record.payMethod = payMethodStr;
    record.items = g_cart;
    record.subtotal = subtotal;
    record.discount = disc;
    record.grandTotal = finalPay;
    record.cashPaid = cashPaid;
    record.change = change;

    g_history.push_back(record);
    g_totalRevenueToday += finalPay;

    // Thermal Receipt Text Formatting
    std::wstringstream ssReceipt;
    ssReceipt << L"===============================================\r\n";
    ssReceipt << L"        KANTIN SEJAHTERA - PINK & BLUE        \r\n";
    ssReceipt << L"     Jl. Kampus Unila No.1, Bandar Lampung    \r\n";
    ssReceipt << L"===============================================\r\n";
    ssReceipt << L"No. Nota  : " << txId << L"\r\n";
    ssReceipt << L"Tanggal   : " << timestamp << L"\r\n";
    ssReceipt << L"Pelanggan : " << customerName << L"\r\n";
    ssReceipt << L"Tipe      : " << orderTypeStr << L"\r\n";
    ssReceipt << L"-----------------------------------------------\r\n";

    for (size_t i = 0; i < g_cart.size(); ++i) {
        const CartItem& item = g_cart[i];
        ssReceipt << item.name << L"\r\n";
        ssReceipt << L"  " << item.qty << L" x " << formatRupiah(item.price)
                  << L" = " << formatRupiah(item.subtotal) << L"\r\n";
    }

    ssReceipt << L"-----------------------------------------------\r\n";
    ssReceipt << L"Subtotal           : " << formatRupiah(subtotal) << L"\r\n";
    if (disc > 0) {
        ssReceipt << L"Diskon             : - " << formatRupiah(disc) << L"\r\n";
    }
    ssReceipt << L"TOTAL BAYAR        : " << formatRupiah(finalPay) << L"\r\n";
    ssReceipt << L"Metode Bayar       : " << payMethodStr << L"\r\n";
    ssReceipt << L"Tunai / Diterima   : " << formatRupiah(cashPaid) << L"\r\n";
    ssReceipt << L"Kembalian          : " << formatRupiah(change) << L"\r\n";
    ssReceipt << L"===============================================\r\n";
    ssReceipt << L"     *** TERIMA KASIH ATAS KUNJUNGAN ***       \r\n";
    ssReceipt << L"===============================================\r\n";

    SetWindowTextW(hReceiptEdit, ssReceipt.str().c_str());

    std::wstringstream ssMsg;
    ssMsg << L"TRANSAKSI BERHASIL!\n\n"
          << L"Total Bayar : " << formatRupiah(finalPay) << L"\n"
          << L"Kembalian   : " << formatRupiah(change) << L"\n\n"
          << L"Struk Nota Pembelian telah dicetak.";
    MessageBoxW(NULL, ssMsg.str().c_str(), L"Sukses Pembayaran", MB_OK | MB_ICONINFORMATION);

    g_cart.clear();
    g_promoDiscountPercent = 0.0;
    SetWindowTextW(hCashEdit, L"");
    SetWindowTextW(hPromoEdit, L"");
    updateCartListView();
}

void processReset() {
    g_cart.clear();
    g_promoDiscountPercent = 0.0;
    SetWindowTextW(hCashEdit, L"");
    SetWindowTextW(hPromoEdit, L"");
    SetWindowTextW(hReceiptEdit, L"");
    SetWindowTextW(hCustomerEdit, L"Pelanggan Umum");
    SetWindowTextW(hQtyEdit, L"1");
    updateCartListView();
}

void processShowHistory() {
    if (g_history.empty()) {
        MessageBoxW(NULL, L"Belum ada riwayat transaksi hari ini.", L"Riwayat", MB_OK | MB_ICONINFORMATION);
        return;
    }

    std::wstringstream ss;
    ss << L"=== RIWAYAT TRANSAKSI HARI INI ===\n\n";
    for (size_t i = 0; i < g_history.size(); ++i) {
        const TransactionRecord& tx = g_history[i];
        ss << i + 1 << L". [" << tx.id << L"] " << tx.timestamp << L"\n"
           << L"   Pelanggan: " << tx.customer << L" (" << tx.orderType << L")\n"
           << L"   Total: " << formatRupiah(tx.grandTotal) << L" | " << tx.payMethod << L"\n\n";
    }
    ss << L"-----------------------------------\n"
       << L"TOTAL OMSET: " << formatRupiah(g_totalRevenueToday);

    MessageBoxW(NULL, ss.str().c_str(), L"Laporan Riwayat Transaksi", MB_OK | MB_ICONINFORMATION);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        initMenuList();

        // Custom Typography
        hFontTitle = CreateFontW(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        hFontSubTitle = CreateFontW(14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        hFontHeader = CreateFontW(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        hFontBold = CreateFontW(14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        hFontMain = CreateFontW(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        hFontMono = CreateFontW(13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Consolas");

        // Custom Pink & Blue Theme Brushes
        hBrushBg = CreateSolidBrush(RGB(15, 23, 42));       // Dark Slate (Background Utama)
        hBrushCard = CreateSolidBrush(RGB(30, 41, 59));     // Card Dark Slate
        hBrushEditBg = CreateSolidBrush(RGB(15, 23, 42));   // Dark Slate Input Field
        hBrushPinkCard = CreateSolidBrush(RGB(131, 24, 67)); // Deep Pink Accent
        hBrushBlueCard = CreateSolidBrush(RGB(12, 74, 110)); // Deep Blue Accent

        // TOP HEADER BANNER (PINK & SKY BLUE EDITION)
        HWND hTitle = CreateWindowW(L"STATIC", L" SISTEM KASIR KANTIN SEJAHTERA - PINK & BLUE EDITION",
            WS_VISIBLE | WS_CHILD | SS_CENTERIMAGE, 15, 10, 1010, 40, hwnd, NULL, NULL, NULL);
        SendMessageW(hTitle, WM_SETFONT, (WPARAM)hFontTitle, TRUE);

        // DASHBOARD QUICK STATS
        hStatRevenueText = CreateWindowW(L"STATIC", L"Total Omset: Rp 0", WS_VISIBLE | WS_CHILD,
            20, 58, 280, 22, hwnd, (HMENU)IDC_STAT_REVENUE_LBL, NULL, NULL);
        SendMessageW(hStatRevenueText, WM_SETFONT, (WPARAM)hFontSubTitle, TRUE);

        hStatCountText = CreateWindowW(L"STATIC", L"Transaksi: 0 Order", WS_VISIBLE | WS_CHILD,
            310, 58, 250, 22, hwnd, (HMENU)IDC_STAT_COUNT_LBL, NULL, NULL);
        SendMessageW(hStatCountText, WM_SETFONT, (WPARAM)hFontSubTitle, TRUE);

        hShowHistoryBtn = CreateWindowW(L"BUTTON", L"Riwayat Transaksi", WS_VISIBLE | WS_CHILD,
            855, 55, 170, 30, hwnd, (HMENU)IDC_SHOW_HISTORY_BTN, NULL, NULL);
        SendMessageW(hShowHistoryBtn, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        HWND hHeaderLeft = CreateWindowW(L"STATIC", L"Daftar Menu & Katalog Kantin", WS_VISIBLE | WS_CHILD,
            20, 92, 480, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hHeaderLeft, WM_SETFONT, (WPARAM)hFontHeader, TRUE);

        HWND hSearchLabel = CreateWindowW(L"STATIC", L"Cari:", WS_VISIBLE | WS_CHILD, 20, 120, 35, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hSearchLabel, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hSearchEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 60, 117, 180, 25, hwnd, (HMENU)IDC_SEARCH_EDIT, NULL, NULL);
        SendMessageW(hSearchEdit, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        HWND hCatLabel = CreateWindowW(L"STATIC", L"Kategori:", WS_VISIBLE | WS_CHILD, 250, 120, 65, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hCatLabel, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hCategoryCombo = CreateWindowW(L"COMBOBOX", NULL, WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST, 320, 117, 180, 120, hwnd, (HMENU)IDC_CATEGORY_COMBO, NULL, NULL);
        SendMessageW(hCategoryCombo, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hCategoryCombo, CB_ADDSTRING, 0, (LPARAM)L"Semua Kategori");
        SendMessageW(hCategoryCombo, CB_ADDSTRING, 0, (LPARAM)L"Makanan");
        SendMessageW(hCategoryCombo, CB_ADDSTRING, 0, (LPARAM)L"Minuman");
        SendMessageW(hCategoryCombo, CB_ADDSTRING, 0, (LPARAM)L"Camilan");
        SendMessageW(hCategoryCombo, CB_SETCURSEL, 0, 0);

        hMenuList = CreateWindowW(L"LISTBOX", NULL, WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOTIFY,
            20, 148, 480, 195, hwnd, (HMENU)IDC_MENU_LIST, NULL, NULL);
        SendMessageW(hMenuList, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        HWND hQtyLabel = CreateWindowW(L"STATIC", L"Porsi:", WS_VISIBLE | WS_CHILD, 20, 354, 45, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hQtyLabel, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hQtyEdit = CreateWindowW(L"EDIT", L"1", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_CENTER, 70, 351, 50, 25, hwnd, (HMENU)IDC_QTY_EDIT, NULL, NULL);
        SendMessageW(hQtyEdit, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hAddBtn = CreateWindowW(L"BUTTON", L"+ TAMBAH KE KERANJANG", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 130, 349, 370, 30, hwnd, (HMENU)IDC_ADD_BTN, NULL, NULL);
        SendMessageW(hAddBtn, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        // Tambah Menu Baru Section
        HWND hNewMenuHeader = CreateWindowW(L"STATIC", L"Kelola / Tambah Menu Baru:", WS_VISIBLE | WS_CHILD, 20, 390, 480, 20, hwnd, NULL, NULL, NULL);
        SendMessageW(hNewMenuHeader, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        hNewNameEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 20, 413, 170, 25, hwnd, (HMENU)IDC_NEW_NAME_EDIT, NULL, NULL);
        SendMessageW(hNewNameEdit, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hNewNameEdit, EM_SETCUEBANNER, TRUE, (LPARAM)L"Nama Menu");

        hNewPriceEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 198, 413, 100, 25, hwnd, (HMENU)IDC_NEW_PRICE_EDIT, NULL, NULL);
        SendMessageW(hNewPriceEdit, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hNewPriceEdit, EM_SETCUEBANNER, TRUE, (LPARAM)L"Harga (Rp)");

        hNewCatCombo = CreateWindowW(L"COMBOBOX", NULL, WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST, 306, 413, 100, 100, hwnd, (HMENU)IDC_NEW_CAT_COMBO, NULL, NULL);
        SendMessageW(hNewCatCombo, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hNewCatCombo, CB_ADDSTRING, 0, (LPARAM)L"Makanan");
        SendMessageW(hNewCatCombo, CB_ADDSTRING, 0, (LPARAM)L"Minuman");
        SendMessageW(hNewCatCombo, CB_ADDSTRING, 0, (LPARAM)L"Camilan");
        SendMessageW(hNewCatCombo, CB_SETCURSEL, 0, 0);

        hAddNewMenuBtn = CreateWindowW(L"BUTTON", L"+ Simpan", WS_VISIBLE | WS_CHILD, 412, 412, 88, 27, hwnd, (HMENU)IDC_ADD_NEW_MENU_BTN, NULL, NULL);
        SendMessageW(hAddNewMenuBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        HWND hHeaderRight = CreateWindowW(L"STATIC", L"Keranjang & Transaksi", WS_VISIBLE | WS_CHILD,
            515, 92, 510, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hHeaderRight, WM_SETFONT, (WPARAM)hFontHeader, TRUE);

        HWND hCustLabel = CreateWindowW(L"STATIC", L"Pelanggan:", WS_VISIBLE | WS_CHILD, 515, 120, 75, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hCustLabel, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hCustomerEdit = CreateWindowW(L"EDIT", L"Pelanggan Umum", WS_VISIBLE | WS_CHILD | WS_BORDER, 595, 117, 160, 25, hwnd, (HMENU)IDC_CUSTOMER_EDIT, NULL, NULL);
        SendMessageW(hCustomerEdit, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hOrderTypeCombo = CreateWindowW(L"COMBOBOX", NULL, WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST, 765, 117, 160, 100, hwnd, (HMENU)IDC_ORDER_TYPE_COMBO, NULL, NULL);
        SendMessageW(hOrderTypeCombo, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hOrderTypeCombo, CB_ADDSTRING, 0, (LPARAM)L"Dine-in (Makan)");
        SendMessageW(hOrderTypeCombo, CB_ADDSTRING, 0, (LPARAM)L"Takeaway (Bungkus)");
        SendMessageW(hOrderTypeCombo, CB_SETCURSEL, 0, 0);

        hCartList = CreateWindowW(L"LISTBOX", NULL, WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL,
            515, 148, 510, 130, hwnd, (HMENU)IDC_CART_LIST, NULL, NULL);
        SendMessageW(hCartList, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hQtyPlusBtn = CreateWindowW(L"BUTTON", L"+1", WS_VISIBLE | WS_CHILD, 515, 283, 45, 26, hwnd, (HMENU)IDC_QTY_PLUS_BTN, NULL, NULL);
        SendMessageW(hQtyPlusBtn, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        hQtyMinusBtn = CreateWindowW(L"BUTTON", L"-1", WS_VISIBLE | WS_CHILD, 565, 283, 45, 26, hwnd, (HMENU)IDC_QTY_MINUS_BTN, NULL, NULL);
        SendMessageW(hQtyMinusBtn, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        hRemoveBtn = CreateWindowW(L"BUTTON", L"Hapus Item", WS_VISIBLE | WS_CHILD, 615, 283, 120, 26, hwnd, (HMENU)IDC_REMOVE_BTN, NULL, NULL);
        SendMessageW(hRemoveBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hClearCartBtn = CreateWindowW(L"BUTTON", L"Kosongkan Keranjang", WS_VISIBLE | WS_CHILD, 740, 283, 185, 26, hwnd, (HMENU)IDC_CLEAR_CART_BTN, NULL, NULL);
        SendMessageW(hClearCartBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        // Subtotal & Discount Calculation Display
        hSubtotalText = CreateWindowW(L"STATIC", L"Subtotal: Rp 0", WS_VISIBLE | WS_CHILD, 515, 315, 510, 20, hwnd, NULL, NULL, NULL);
        SendMessageW(hSubtotalText, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hDiscText = CreateWindowW(L"STATIC", L"Diskon Otomatis & Promo: Rp 0", WS_VISIBLE | WS_CHILD, 515, 335, 510, 20, hwnd, NULL, NULL, NULL);
        SendMessageW(hDiscText, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hFinalText = CreateWindowW(L"STATIC", L"TOTAL BAYAR: Rp 0", WS_VISIBLE | WS_CHILD, 515, 355, 510, 30, hwnd, (HMENU)IDC_FINAL_TEXT_LABEL, NULL, NULL);
        SendMessageW(hFinalText, WM_SETFONT, (WPARAM)hFontTitle, TRUE);

        // Promo Code Row
        HWND hPromoLabel = CreateWindowW(L"STATIC", L"Kode Promo:", WS_VISIBLE | WS_CHILD, 515, 392, 85, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hPromoLabel, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hPromoEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 605, 389, 120, 25, hwnd, (HMENU)IDC_PROMO_EDIT, NULL, NULL);
        SendMessageW(hPromoEdit, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hPromoEdit, EM_SETCUEBANNER, TRUE, (LPARAM)L"PINKBLUE");

        hApplyPromoBtn = CreateWindowW(L"BUTTON", L"Pakai Promo", WS_VISIBLE | WS_CHILD, 730, 388, 115, 26, hwnd, (HMENU)IDC_APPLY_PROMO_BTN, NULL, NULL);
        SendMessageW(hApplyPromoBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        // Payment Options Row
        HWND hPayMethodLabel = CreateWindowW(L"STATIC", L"Metode Pembayaran:", WS_VISIBLE | WS_CHILD, 515, 422, 140, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hPayMethodLabel, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hPayMethodCombo = CreateWindowW(L"COMBOBOX", NULL, WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST, 660, 419, 180, 100, hwnd, (HMENU)IDC_PAY_METHOD_COMBO, NULL, NULL);
        SendMessageW(hPayMethodCombo, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hPayMethodCombo, CB_ADDSTRING, 0, (LPARAM)L"Tunai (Cash)");
        SendMessageW(hPayMethodCombo, CB_ADDSTRING, 0, (LPARAM)L"QRIS / E-Wallet");
        SendMessageW(hPayMethodCombo, CB_ADDSTRING, 0, (LPARAM)L"Transfer Bank");
        SendMessageW(hPayMethodCombo, CB_SETCURSEL, 0, 0);

        // Cash Input Row
        HWND hCashLabel = CreateWindowW(L"STATIC", L"Uang Diterima (Rp):", WS_VISIBLE | WS_CHILD, 515, 452, 140, 22, hwnd, NULL, NULL, NULL);
        SendMessageW(hCashLabel, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        hCashEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 660, 449, 180, 26, hwnd, (HMENU)IDC_CASH_EDIT, NULL, NULL);
        SendMessageW(hCashEdit, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        // Quick Cash Nominal Buttons
        hQuickExactBtn = CreateWindowW(L"BUTTON", L"Uang Pas", WS_VISIBLE | WS_CHILD, 515, 481, 80, 25, hwnd, (HMENU)IDC_QUICK_EXACT_BTN, NULL, NULL);
        SendMessageW(hQuickExactBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hQuick20kBtn = CreateWindowW(L"BUTTON", L"20.000", WS_VISIBLE | WS_CHILD, 600, 481, 70, 25, hwnd, (HMENU)IDC_QUICK_20K_BTN, NULL, NULL);
        SendMessageW(hQuick20kBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hQuick50kBtn = CreateWindowW(L"BUTTON", L"50.000", WS_VISIBLE | WS_CHILD, 675, 481, 70, 25, hwnd, (HMENU)IDC_QUICK_50K_BTN, NULL, NULL);
        SendMessageW(hQuick50kBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hQuick100kBtn = CreateWindowW(L"BUTTON", L"100.000", WS_VISIBLE | WS_CHILD, 750, 481, 75, 25, hwnd, (HMENU)IDC_QUICK_100K_BTN, NULL, NULL);
        SendMessageW(hQuick100kBtn, WM_SETFONT, (WPARAM)hFontMain, TRUE);

        hChangeText = CreateWindowW(L"STATIC", L"Kembalian: Rp 0", WS_VISIBLE | WS_CHILD, 515, 510, 510, 22, hwnd, (HMENU)IDC_CHANGE_TEXT_LBL, NULL, NULL);
        SendMessageW(hChangeText, WM_SETFONT, (WPARAM)hFontHeader, TRUE);

        // Checkout & Reset Action Buttons
        hPayBtn = CreateWindowW(L"BUTTON", L" BAYAR & CETAK STRUK NOTA", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            515, 537, 340, 38, hwnd, (HMENU)IDC_PAY_BTN, NULL, NULL);
        SendMessageW(hPayBtn, WM_SETFONT, (WPARAM)hFontHeader, TRUE);

        hResetBtn = CreateWindowW(L"BUTTON", L"Reset / Baru", WS_VISIBLE | WS_CHILD,
            860, 537, 165, 38, hwnd, (HMENU)IDC_RESET_BTN, NULL, NULL);
        SendMessageW(hResetBtn, WM_SETFONT, (WPARAM)hFontHeader, TRUE);

        // Thermal Receipt Section
        HWND hReceiptLabel = CreateWindowW(L"STATIC", L"Pratinjau Struk Pembelian (Thermal Receipt):", WS_VISIBLE | WS_CHILD,
            20, 450, 480, 20, hwnd, NULL, NULL, NULL);
        SendMessageW(hReceiptLabel, WM_SETFONT, (WPARAM)hFontHeader, TRUE);

        hReceiptEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
            20, 473, 480, 137, hwnd, (HMENU)IDC_RECEIPT_EDIT, NULL, NULL);
        SendMessageW(hReceiptEdit, WM_SETFONT, (WPARAM)hFontMono, TRUE);

        filterAndRenderMenu();
        updateSummaryUI();
        break;
    }

    case WM_CTLCOLORSTATIC: {
        HDC hdcStatic = (HDC)wParam;
        HWND hCtrl = (HWND)lParam;
        int id = GetDlgCtrlID(hCtrl);

        SetBkMode(hdcStatic, TRANSPARENT);

        // Highlighting Total Bayar with Bright Neon Pink
        if (id == IDC_FINAL_TEXT_LABEL || id == IDC_STAT_REVENUE_LBL) {
            SetTextColor(hdcStatic, RGB(244, 114, 182)); // Bright Pink
            return (INT_PTR)hBrushBg;
        } 
        // Highlighting Stats and Change text with Sky Blue
        else if (id == IDC_STAT_COUNT_LBL || id == IDC_CHANGE_TEXT_LBL) {
            SetTextColor(hdcStatic, RGB(56, 189, 248)); // Sky Blue
            return (INT_PTR)hBrushBg;
        } 
        else {
            SetTextColor(hdcStatic, RGB(241, 245, 249)); // Light White Slate
            return (INT_PTR)hBrushBg;
        }
    }

    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX: {
        HDC hdcEdit = (HDC)wParam;
        SetTextColor(hdcEdit, RGB(241, 245, 249));   // Light White Text
        SetBkColor(hdcEdit, RGB(30, 41, 59));        // Slate Dark Input Box
        return (INT_PTR)hBrushCard;
    }

    case WM_COMMAND: {
        int wmId = LOWORD(wParam);
        int code = HIWORD(wParam);

        if ((wmId == IDC_SEARCH_EDIT && code == EN_CHANGE) || (wmId == IDC_CATEGORY_COMBO && code == CBN_SELCHANGE)) {
            filterAndRenderMenu();
        }

        if (wmId == IDC_CASH_EDIT && code == EN_CHANGE) {
            updateSummaryUI();
        }

        if (wmId == IDC_PAY_METHOD_COMBO && code == CBN_SELCHANGE) {
            int payMethodIdx = (int)SendMessageW(hPayMethodCombo, CB_GETCURSEL, 0, 0);
            if (payMethodIdx != 0) {
                EnableWindow(hCashEdit, FALSE);
            } else {
                EnableWindow(hCashEdit, TRUE);
            }
            updateSummaryUI();
        }

        switch (wmId) {
        case IDC_ADD_BTN:
            processAddItem();
            break;
        case IDC_QTY_PLUS_BTN:
            processAdjustQty(1);
            break;
        case IDC_QTY_MINUS_BTN:
            processAdjustQty(-1);
            break;
        case IDC_REMOVE_BTN:
            processRemoveItem();
            break;
        case IDC_CLEAR_CART_BTN:
            processClearCart();
            break;
        case IDC_APPLY_PROMO_BTN:
            processApplyPromo();
            break;
        case IDC_ADD_NEW_MENU_BTN:
            processAddNewMenu();
            break;
        case IDC_PAY_BTN:
            processPayment();
            break;
        case IDC_RESET_BTN:
            processReset();
            break;
        case IDC_SHOW_HISTORY_BTN:
            processShowHistory();
            break;

        case IDC_QUICK_EXACT_BTN: {
            double subtotal = calculateSubtotal();
            double disc = calculateDiscount(subtotal);
            double finalPay = subtotal - disc;
            SetWindowTextW(hCashEdit, std::to_wstring(static_cast<long long>(finalPay)).c_str());
            updateSummaryUI();
            break;
        }
        case IDC_QUICK_20K_BTN:
            SetWindowTextW(hCashEdit, L"20000");
            updateSummaryUI();
            break;
        case IDC_QUICK_50K_BTN:
            SetWindowTextW(hCashEdit, L"50000");
            updateSummaryUI();
            break;
        case IDC_QUICK_100K_BTN:
            SetWindowTextW(hCashEdit, L"100000");
            updateSummaryUI();
            break;
        }
        break;
    }

    case WM_DESTROY:
        if (hFontTitle) DeleteObject(hFontTitle);
        if (hFontSubTitle) DeleteObject(hFontSubTitle);
        if (hFontHeader) DeleteObject(hFontHeader);
        if (hFontBold) DeleteObject(hFontBold);
        if (hFontMain) DeleteObject(hFontMain);
        if (hFontMono) DeleteObject(hFontMono);
        if (hBrushBg) DeleteObject(hBrushBg);
        if (hBrushCard) DeleteObject(hBrushCard);
        if (hBrushEditBg) DeleteObject(hBrushEditBg);
        if (hBrushPinkCard) DeleteObject(hBrushPinkCard);
        if (hBrushBlueCard) DeleteObject(hBrushBlueCard);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_WIN95_CLASSES;
    InitCommonControlsEx(&icex);

    const wchar_t CLASS_NAME[] = L"KantinSejahteraPinkBluePOS";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(RGB(15, 23, 42)); // Slate Dark Base Background
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    if (!RegisterClassW(&wc)) {
        MessageBoxW(NULL, L"Gagal mendaftarkan Window Class!", L"Error Utama", MB_OK | MB_ICONERROR);
        return 0;
    }

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"Sistem Kasir Kantin Sejahtera - Pink & Blue Edition",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 1060, 660,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}