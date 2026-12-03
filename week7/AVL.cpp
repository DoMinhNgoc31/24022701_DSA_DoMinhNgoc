#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

// Một nút trong cây AVL, lưu khóa, 2 nhánh con và chiều cao của chính nút đó
struct NutAVL {
    int giaTri;
    NutAVL* trai;
    NutAVL* phai;
    int chieuCao; // Nút lá khởi tạo chiều cao bằng 1

    NutAVL(int k) : giaTri(k), trai(nullptr), phai(nullptr), chieuCao(1) {}
};

// Lấy chiều cao an toàn (nút rỗng có chiều cao 0)
int layChieuCao(const NutAVL* nut) {
    return nut ? nut->chieuCao : 0;
}

// Tính lại chiều cao dựa trên hai nhánh con lớn nhất
void capNhatChieuCao(NutAVL* nut) {
    if (nut) {
        nut->chieuCao = 1 + max(layChieuCao(nut->trai), layChieuCao(nut->phai));
    }
}

// Hệ số cân bằng: > 1 là lệch sang trái, < -1 là lệch sang phải
int heSoCanBang(const NutAVL* nut) {
    return nut ? (layChieuCao(nut->trai) - layChieuCao(nut->phai)) : 0;
}

// ---------- Các phép xoay giữ cân bằng ----------
/*
        nutTren              nutConTrai
         /   \                  /    \
   nutConTrai  C     --->      A    nutTren
     /   \                           /   \
    A     B                         B     C
*/
NutAVL* xoayPhai(NutAVL* nutTren) {
    NutAVL* nutConTrai = nutTren->trai;
    nutTren->trai = nutConTrai->phai;
    nutConTrai->phai = nutTren;

    capNhatChieuCao(nutTren);
    capNhatChieuCao(nutConTrai);
    return nutConTrai; // Trả về gốc mới của cây con sau khi xoay
}

/*
     nutTren                nutConPhai
      /    \                   /     \
     A    nutConPhai  --->  nutTren   C
            /   \           /   \
           B     C         A     B
*/
NutAVL* xoayTrai(NutAVL* nutTren) {
    NutAVL* nutConPhai = nutTren->phai;
    nutTren->phai = nutConPhai->trai;
    nutConPhai->trai = nutTren;

    capNhatChieuCao(nutTren);
    capNhatChieuCao(nutConPhai);
    return nutConPhai; // Trả về gốc mới của cây con sau khi xoay
}

// Kiểm tra độ lệch của một nút và thực hiện xoay nếu cần
NutAVL* canBangLai(NutAVL* nut) {
    capNhatChieuCao(nut);
    int chenhLech = heSoCanBang(nut);

    // Trường hợp mất cân bằng về phía trái
    if (chenhLech > 1) {
        if (heSoCanBang(nut->trai) < 0) {
            // Dạng Trái - Phải: xoay trái con trái trước rồi xoay phải nút hiện tại
            nut->trai = xoayTrai(nut->trai);
        }
        return xoayPhai(nut); // Dạng Trái - Trái
    }

    // Trường hợp mất cân bằng về phía phải
    if (chenhLech < -1) {
        if (heSoCanBang(nut->phai) > 0) {
            // Dạng Phải - Trái: xoay phải con phải trước rồi xoay trái nút hiện tại
            nut->phai = xoayPhai(nut->phai);
        }
        return xoayTrai(nut); // Dạng Phải - Phải
    }

    return nut;
}

// ---------- Thêm, xóa và tìm kiếm ----------
NutAVL* chenKhoa(NutAVL* nut, int khoa) {
    if (!nut) {
        return new NutAVL(khoa);
    }

    if (khoa < nut->giaTri) {
        nut->trai = chenKhoa(nut->trai, khoa);
    } else if (khoa > nut->giaTri) {
        nut->phai = chenKhoa(nut->phai, khoa);
    } else {
        return nut; // Bỏ qua nếu khóa đã tồn tại
    }

    return canBangLai(nut);
}

// Tìm nút có giá trị nhỏ nhất trong một cây con (đi hết sang trái)
NutAVL* timNutNhoNhat(NutAVL* nut) {
    while (nut && nut->trai) {
        nut = nut->trai;
    }
    return nut;
}

NutAVL* xoaKhoa(NutAVL* nut, int khoa) {
    if (!nut) {
        return nullptr;
    }

    if (khoa < nut->giaTri) {
        nut->trai = xoaKhoa(nut->trai, khoa);
    } else if (khoa > nut->giaTri) {
        nut->phai = xoaKhoa(nut->phai, khoa);
    } else {
        // Nút có 0 hoặc 1 con: thay thế trực tiếp bằng nhánh con còn lại (hoặc nullptr)
        if (!nut->trai || !nut->phai) {
            NutAVL* conThayThe = nut->trai ? nut->trai : nut->phai;
            delete nut;
            return conThayThe;
        }

        // Nút có đủ 2 con: lấy giá trị nhỏ nhất của cây con phải làm kế nhiệm
        NutAVL* nutKeNhiem = timNutNhoNhat(nut->phai);
        nut->giaTri = nutKeNhiem->giaTri;
        nut->phai = xoaKhoa(nut->phai, nutKeNhiem->giaTri);
    }

    return canBangLai(nut);
}

bool kiemTraTonTai(const NutAVL* nut, int khoa) {
    const NutAVL* conTro = nut;
    while (conTro) {
        if (khoa == conTro->giaTri) {
            return true;
        }
        conTro = (khoa < conTro->giaTri) ? conTro->trai : conTro->phai;
    }
    return false;
}

// Duyệt trung tố (trái -> gốc -> phải) để in dãy tăng dần
void duyetTrungTo(const NutAVL* nut) {
    if (!nut) return;
    duyetTrungTo(nut->trai);
    cout << nut->giaTri << ' ';
    duyetTrungTo(nut->phai);
}

// Vẽ cây theo chiều ngang (nhánh phải ở trên, nhánh trái ở dưới)
void veCayNgang(const NutAVL* nut, int muc = 0) {
    if (!nut) return;
    veCayNgang(nut->phai, muc + 1);
    cout << string(muc * 4, ' ') << nut->giaTri << '\n';
    veCayNgang(nut->trai, muc + 1);
}

// Giải phóng toàn bộ vùng nhớ đã cấp phát cho cây
void xoaToanBoCay(NutAVL* nut) {
    if (!nut) return;
    xoaToanBoCay(nut->trai);
    xoaToanBoCay(nut->phai);
    delete nut;
}

int main() {
    NutAVL* nutGoc = nullptr;

    // Chèn lần lượt các phần tử và quan sát cây tự cân bằng
    int duLieuMau[] = {10, 20, 30, 40, 50, 25};
    for (int so : duLieuMau) {
        nutGoc = chenKhoa(nutGoc, so);
    }

    cout << "Cay AVL sau khi chen 10,20,30,40,50,25:\n";
    veCayNgang(nutGoc);

    cout << "Duyet trung to: ";
    duyetTrungTo(nutGoc);

    cout << "\nChieu cao cay: " << layChieuCao(nutGoc) << '\n';
    cout << "Tim 30: " << kiemTraTonTai(nutGoc, 30)
         << " | Tim 99: " << kiemTraTonTai(nutGoc, 99) << '\n';

    nutGoc = xoaKhoa(nutGoc, 40);
    cout << "\nSau khi xoa 40:\n";
    veCayNgang(nutGoc);

    cout << "Duyet trung to: ";
    duyetTrungTo(nutGoc);
    cout << '\n';

    xoaToanBoCay(nutGoc);
    return 0;
}
