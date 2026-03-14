#include "loss/CrossEntropy.h"
#include "ann/functions.h"

CrossEntropy::CrossEntropy(LossReduction reduction): ILossLayer(reduction){
    
}

CrossEntropy::CrossEntropy(const CrossEntropy& orig):
ILossLayer(orig){
}

CrossEntropy::~CrossEntropy() {
}

double CrossEntropy::forward(xt::xarray<double> X, xt::xarray<double> t){
    //YOUR CODE IS HERE
    this->m_aCached_Ypred = X;
    this->m_aYtarget = t;
    return cross_entropy(X, t, (this->m_eReduction == REDUCE_MEAN));
}
xt::xarray<double> CrossEntropy::backward() {
    //YOUR CODE IS HERE
    xt::xarray<double> DY;
    DY = - (this->m_aYtarget / (this->m_aCached_Ypred + 1e-7));
    if (this->m_eReduction == REDUCE_MEAN)
        DY = DY / (this->m_aYtarget.shape(0));

    return DY;
}