#include <cmath>
#include <vector>
#include <algorithm>

struct V3 { double x, y, z; };

extern "C" void render_hyper3d(double ax, double ay, int w, int h, unsigned int bg, unsigned int fg, unsigned int* fb) {
    if (w <= 0 || h <= 0) return;
    std::fill(fb, fb + (w * h), bg);

    std::vector<V3> v = {{-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},{-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1}};
    std::vector<V3> r(8);
    std::vector<double> sx(8), sy(8);
    double cx = cos(ax), s_x = sin(ax), cy = cos(ay), s_y = sin(ay);
    double sc = (w < h ? w : h) * 0.28;

    for (int i = 0; i < 8; ++i) {
        double x = v.at(i).x * cy + v.at(i).z * s_y;
        double z = -v.at(i).x * s_y + v.at(i).z * cy;
        double y = v.at(i).y * cx - z * s_x;
        double z2 = v.at(i).y * s_x + z * cx;
        r.at(i) = {x, y, z2};
        double f = 3.5 / (3.5 + z2);
        sx.at(i) = w * 0.5 + x * sc * f;
        sy.at(i) = h * 0.5 + y * sc * f;
    }

    std::vector<std::vector<int>> faces = {{0,1,2,3},{5,4,7,6},{4,0,3,7},{1,5,6,2},{3,2,6,7},{4,5,1,0}};
    std::vector<int> ord = {0,1,2,3,4,5};
    std::vector<double> fz(6);
    for (int i = 0; i < 6; ++i) {
        auto& q = faces.at(i);
        fz.at(i) = r.at(q.at(0)).z + r.at(q.at(1)).z + r.at(q.at(2)).z + r.at(q.at(3)).z;
    }
    std::sort(ord.begin(), ord.end(), [&](int a, int b) { return fz.at(a) > fz.at(b); });

    unsigned char fr = (fg >> 16) & 0xFF, fg_c = (fg >> 8) & 0xFF, fb_c = fg & 0xFF;
    for (int f : ord) {
        auto& q = faces.at(f);
        int i0 = q.at(0), i1 = q.at(1), i2 = q.at(2), i3 = q.at(3);
        if ((sx.at(i1) - sx.at(i0)) * (sy.at(i2) - sy.at(i0)) - (sy.at(i1) - sy.at(i0)) * (sx.at(i2) - sx.at(i0)) >= 0) continue;

        double sh = std::max(0.25, std::min(1.0, 0.75 - fz.at(f) * 0.12));
        unsigned int col = 0xFF000000 | ((int)(fr * sh) << 16) | ((int)(fg_c * sh) << 8) | (int)(fb_c * sh);

        std::vector<int> qx = {(int)sx.at(i0), (int)sx.at(i1), (int)sx.at(i2), (int)sx.at(i3)};
        std::vector<int> qy = {(int)sy.at(i0), (int)sy.at(i1), (int)sy.at(i2), (int)sy.at(i3)};
        int minY = std::max(0, *std::min_element(qy.begin(), qy.end()));
        int maxY = std::min(h - 1, *std::max_element(qy.begin(), qy.end()));

        for (int y = minY; y <= maxY; ++y) {
            std::vector<int> nodes;
            for (int j = 0, k = 3; j < 4; k = j++)
                if ((qy.at(j) < y && qy.at(k) >= y) || (qy.at(k) < y && qy.at(j) >= y))
                    nodes.push_back(qx.at(j) + (y - qy.at(j)) * (qx.at(k) - qx.at(j)) / (qy.at(k) - qy.at(j)));
            if (nodes.size() >= 2) {
                std::sort(nodes.begin(), nodes.end());
                int x0 = std::max(0, nodes.front()), x1 = std::min(w - 1, nodes.back());
                std::fill(fb + y * w + x0, fb + y * w + x1 + 1, col);
            }
        }
    }
}
