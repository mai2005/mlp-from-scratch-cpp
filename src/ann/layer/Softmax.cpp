#include "layer/Softmax.h"
#include "ann/functions.h"
#include "sformat/fmt_lib.h"
#include <filesystem> //require C++17
namespace fs = std::filesystem;

Softmax::Softmax(int axis, string name): m_nAxis(axis) {
    if(trim(name).size() != 0) m_sName = name;
    else m_sName = "Softmax_" + to_string(++m_unLayer_idx);
}

Softmax::Softmax(const Softmax& orig) {
}

Softmax::~Softmax() {
}

xt::xarray<double> Softmax::forward(xt::xarray<double> X) {
    //YOUR CODE IS HERE
    xt::xarray<double> Y = softmax(X, this->m_nAxis);
    this->m_aCached_Y = Y;
    return Y;
}
xt::xarray<double> Softmax::backward(xt::xarray<double> DY) {
    //YOUR CODE IS HERE
    xt::xarray<double> DX = xt::zeros_like(DY);
    xt::xarray<double> diag_Y;
    xt::xarray<double> outer_product;
    xt::xarray<double> sub;
    if (DY.dimension()==1)
    {
        diag_Y = xt::diag(this->m_aCached_Y);
        outer_product = xt::linalg::outer(this->m_aCached_Y, this->m_aCached_Y);
        sub = diag_Y - outer_product;
        DX = xt::linalg::dot(sub, DY);
    }
    else
    {
        diag_Y = diag_stack(this->m_aCached_Y);
        outer_product = outer_stack(this->m_aCached_Y, this->m_aCached_Y);
        sub = diag_Y - outer_product;
        DX = matmul_on_stack(sub, DY);
    }
     
    return DX;
}

string Softmax::get_desc(){
    string desc = fmt::format("{:<10s}, {:<15s}: {:4d}",
                    "Softmax", this->getname(), m_nAxis);
    return desc;
}
