#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// Một nút trong cây 2-3: chứa tối đa 2 khóa bình thường (tạm thời 3 khi tràn)
struct Nut23 {
    vector<int> khoa;       // Danh sách khóa đã sắp xếp tăng dần
    vector<Nut23*> con;     // Danh sách nút con (rỗng nếu là nút lá)

    bool laNutLa() const { return con.empty(); }
};

// Thông tin trả về khi một nút bị tách đôi do có 3 khóa
struct KetQuaTach {
    bool daTach = false;
    int khoaGiua = 0;
    Nut23* nhanhTrai = nullptr;
    Nut23* nhanhPhai = nullptr;
};

class Cay23 {
public:
    Nut23* goc = nullptr;

    ~Cay23() { giaiPhong(goc); }

    // Kiểm tra xem một giá trị có tồn tại trong cây hay không
    bool timKiem(int giaTri) const {
        Nut23* hienTai = goc;
        while (hienTai) {
            if (find(hienTai->khoa.begin(), hienTai->khoa.end(), giaTri) != hienTai->khoa.end()) {
                return true;
            }
            if (hienTai->laNutLa()) {
                return false;
            }
            size_t viTriCon = xacDinhNhanh(hienTai, giaTri);
            hienTai = hienTai->con[viTriCon];
        }
        return false;
    }

    // Thêm khóa mới vào cây và nâng chiều cao nếu gốc bị tách
    void them(int giaTri) {
        if (!goc) {
            goc = new Nut23();
            goc->khoa.push_back(giaTri);
            return;
        }

        KetQuaTach kq = themDeQuy(goc, giaTri);
        if (kq.daTach) {
            Nut23* gocMoi = new Nut23();
            gocMoi->khoa = {kq.khoaGiua};
            gocMoi->con = {kq.nhanhTrai, kq.nhanhPhai};
            goc = gocMoi;
        }
    }

    // In toàn bộ khóa theo thứ tự tăng dần (duyệt trung tố)
    void duyetTangDan() const {
        duyetDeQuy(goc);
        cout << '\n';
    }

    // Hiển thị cấu trúc cây theo từng mức từ trên xuống dưới
    void inTheoTang() const {
        vector<Nut23*> hangDoiTang;
        if (goc) {
            hangDoiTang.push_back(goc);
        }

        int tang = 0;
        while (!hangDoiTang.empty()) {
            cout << "Tang " << tang << ": ";
            vector<Nut23*> tangKeTiep;

            for (Nut23* nut : hangDoiTang) {
                cout << '[';
                for (size_t i = 0; i < nut->khoa.size(); i++) {
                    if (i > 0) cout << '|';
                    cout << nut->khoa[i];
                }
                cout << "]  ";

                for (Nut23* nutCon : nut->con) {
                    tangKeTiep.push_back(nutCon);
                }
            }

            cout << '\n';
            hangDoiTang = move(tangKeTiep);
            tang++;
        }
    }

private:
    // Tìm chỉ số nhánh con phù hợp để đi tiếp xuống dưới
    static size_t xacDinhNhanh(const Nut23* nut, int giaTri) {
        size_t idx = 0;
        while (idx < nut->khoa.size() && giaTri > nut->khoa[idx]) {
            idx++;
        }
        return idx;
    }

    // Đệ quy chèn khóa; trả về KetQuaTach nếu nút hiện tại bị tràn (3 khóa)
    KetQuaTach themDeQuy(Nut23* nut, int giaTri) {
        // Không chèn khóa đã xuất hiện
        if (find(nut->khoa.begin(), nut->khoa.end(), giaTri) != nut->khoa.end()) {
            return KetQuaTach();
        }

        if (nut->laNutLa()) {
            nut->khoa.push_back(giaTri);
            sort(nut->khoa.begin(), nut->khoa.end());
        } else {
            size_t pos = xacDinhNhanh(nut, giaTri);
            KetQuaTach kqCon = themDeQuy(nut->con[pos], giaTri);
            if (!kqCon.daTach) {
                return KetQuaTach();
            }

            // Đưa khóa giữa của con lên nút cha và thay 1 con cũ bằng 2 con mới
            nut->khoa.insert(nut->khoa.begin() + pos, kqCon.khoaGiua);
            nut->con.erase(nut->con.begin() + pos);
            nut->con.insert(nut->con.begin() + pos, kqCon.nhanhPhai);
            nut->con.insert(nut->con.begin() + pos, kqCon.nhanhTrai);
        }

        // Tách nút khi số khóa đạt 3
        if (nut->khoa.size() == 3) {
            Nut23* trai = new Nut23();
            Nut23* phai = new Nut23();
            trai->khoa = {nut->khoa[0]};
            phai->khoa = {nut->khoa[2]};

            if (!nut->laNutLa()) {
                trai->con = {nut->con[0], nut->con[1]};
                phai->con = {nut->con[2], nut->con[3]};
            }

            KetQuaTach kq;
            kq.daTach = true;
            kq.khoaGiua = nut->khoa[1];
            kq.nhanhTrai = trai;
            kq.nhanhPhai = phai;

            delete nut; // Giải phóng nút cũ sau khi đã tách thành 2 nút mới
            return kq;
        }

        return KetQuaTach();
    }

    void duyetDeQuy(const Nut23* nut) const {
        if (!nut) return;
        for (size_t i = 0; i < nut->khoa.size(); i++) {
            if (!nut->laNutLa()) {
                duyetDeQuy(nut->con[i]);
            }
            cout << nut->khoa[i] << ' ';
        }
        if (!nut->laNutLa()) {
            duyetDeQuy(nut->con.back());
        }
    }

    static void giaiPhong(Nut23* nut) {
        if (!nut) return;
        for (Nut23* nutCon : nut->con) {
            giaiPhong(nutCon);
        }
        delete nut;
    }
};

int main() {
    Cay23 cay;
    vector<int> dayKhoa = {10, 20, 30, 40, 50, 60, 70, 5, 15, 25};

    for (int so : dayKhoa) {
        cay.them(so);
        cout << "\nSau khi them " << so << ":\n";
        cay.inTheoTang();
    }

    cout << "\nKet qua duyet tang dan: ";
    cay.duyetTangDan();

    cout << "Tim 40: " << cay.timKiem(40)
         << " | Tim 99: " << cay.timKiem(99) << '\n';

    return 0;
}
