#ifndef QUATERNION_H
#define QUATERNION_H

class vector;

class quaternion {
public:
    quaternion() : re(0), i(0), j(0), k(0) {}
    quaternion(double re, double i, double j, double k) : re(re), i(i), j(j), k(k) {}
    quaternion(const quaternion& other) : re(other.get_re()), i(other.get_i()), j(other.get_j()), k(other.get_k()) {}
    quaternion(const vector& other);

    quaternion operator*(const quaternion& r_value) const;
    quaternion operator*(double scal) const;
    quaternion inverse() const;
    quaternion conj() const;
    double norm() const;

    double get_re() const {return re;}
    double get_i() const {return i;}
    double get_j() const {return j;}
    double get_k() const {return k;}

    void set_re(double re) {this->re = re;}
    void set_i(double i) {this->i = i;}
    void set_j(double j) {this->j = j;}
    void set_k(double k) {this->k = k;}
private:
    double re;
    double i;
    double j;
    double k;
};

class vector {
public:
    vector() : x(0), y(0), z(0) {}
    vector(double x, double y, double z) : x(x), y(y), z(z) {}
    vector (const vector& other) : x(other.get_x()), y(other.get_y()), z(other.get_z()) {}
    vector(const quaternion& q) : x(q.get_i()), y(q.get_j()), z(q.get_k()) {}

    double get_x() const {return x;}
    double get_y() const {return y;}
    double get_z() const {return z;}

    void set_x(double x) {this->x = x;}
    void set_y(double y) {this->y = y;}
    void set_z(double z) {this->z = z;}

    vector rotate(const vector& v, double angle) const;
    vector normalized() const;

private:
    double x;
    double y;
    double z;
};

#endif