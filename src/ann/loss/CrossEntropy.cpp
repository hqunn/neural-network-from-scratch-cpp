/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cppFiles/class.cc to edit this template
 */

/* 
 * File:   CrossEntropy.cpp
 * Author: ltsach
 * 
 * Created on August 25, 2024, 2:47 PM
 */

#include "loss/CrossEntropy.h"
#include "ann/functions.h"

const double EPSILON = 1e-7;

CrossEntropy::CrossEntropy(LossReduction reduction): ILossLayer(reduction){
    
}

CrossEntropy::CrossEntropy(const CrossEntropy& orig):
ILossLayer(orig){
}

CrossEntropy::~CrossEntropy() {
}

double CrossEntropy::forward(xt::xarray<double> X, xt::xarray<double> t){
    m_aYtarget = t;
    m_aCached_Ypred = X;
    xt::xarray<double> log_X = xt::log(X + EPSILON);
    //xt::xarray<double> loss = -xt::sum(t * log_X, {0}) / t.size();
    xt::xarray<double> loss = -xt::sum(t * log_X, {1});
    // Apply reduction
    if (m_eReduction == REDUCE_MEAN) {
        return xt::mean(loss)();
    } else if (m_eReduction == REDUCE_SUM) {
        return xt::sum(loss)();
    } else {
        return loss();
    }
}

xt::xarray<double> CrossEntropy::backward() {
    // gradient
    xt::xarray<double> grad = -m_aYtarget / (m_aCached_Ypred + EPSILON);

    if (m_eReduction == REDUCE_MEAN) {
        grad /= m_aYtarget.shape()[0];
    } else if (m_eReduction == REDUCE_SUM) {
    } else if (m_eReduction == REDUCE_NONE) {
    }

    return grad;
}