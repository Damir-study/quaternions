#include "quaternion.h"
#include <cmath>
#include <stdexcept>

quaternion::quaternion(const vector& other) : re(0), i(other.get_x()), j(other.get_y()), k(other.get_z()) {}

quaternion quaternion::operator*(const quaternion& r_value) const{
    quaternion res;
    double a=get_re(), b=get_i(), c=get_j(), d=get_k();
    double m=r_value.get_re(), l=r_value.get_i(), t=r_value.get_j(), n=r_value.get_k();

    res.set_re(a*m-b*l-c*t-d*n);
    res.set_i(a*l+b*m+c*n-d*t);
    res.set_j(a*t-b*n+c*m+d*l);
    res.set_k(a*n+b*t-c*l+d*m);

    return res;
}

quaternion quaternion::operator*(double scal) const {
    return quaternion(get_re()*scal, get_i()*scal, get_j()*scal, get_k()*scal);
}

quaternion quaternion::inverse() const {
    double n = norm()*norm();

    if (n == 0) throw std::runtime_error("ZERO QUATERNION");

    return quaternion(conj()*(1/n));
}

quaternion quaternion::conj() const {
    return quaternion(get_re(), -1*get_i(),-1*get_j(),-1*get_k());
}

double quaternion::norm() const {
    return sqrt(get_re()*get_re() + get_i()*get_i() + get_j()*get_j() + get_k()*get_k());
}




vector vector::rotate(const vector& v, double angle) const {
    vector v_normalized = v.normalized();
    quaternion q(cos(angle/2), sin(angle/2)*v_normalized.get_x(), sin(angle/2)*v_normalized.get_y(), sin(angle/2)*v_normalized.get_z());
    quaternion q_conj = q.conj();

    quaternion q_a(*this); 

    quaternion res = q * q_a * q_conj;
    return vector(res);
}

vector vector::normalized() const {
    double length = sqrt(get_x()*get_x()+get_y()*get_y()+get_z()*get_z());

    if (length == 0) throw std::runtime_error("ZERO VECTOR");

    return vector(get_x()/length, get_y()/length, get_z()/length);
}