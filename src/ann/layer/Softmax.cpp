/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cppFiles/class.cc to edit this template
 */

/* 
 * File:   Softmax.cpp
 * Author: ltsach
 * 
 * Created on August 25, 2024, 2:46 PM
 */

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
    m_aCached_Y = softmax(X, m_nAxis);
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
    return m_aCached_Y;
}

xt::xarray<double> Softmax::backward(xt::xarray<double> DY) {
    // Initialize dZ with zeros, matching the shape of DY
    xt::xarray<double> dZ = xt::zeros_like(DY);
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
    // Compute dZ for each sample in the batch
    for (std::size_t i = 0; i < DY.shape()[0]; ++i) {
        auto y = xt::view(m_aCached_Y, i, xt::all());
        auto dy = xt::view(DY, i, xt::all());

        // Create DIAG(y)
        xt::xarray<double> diag_y = xt::diag(y);

        // Compute the outer product y ⊗ y^T
        xt::xarray<double> outer_yy = xt::linalg::outer(y, y);
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
        // Compute the Jacobian matrix (DIAG(y) - y ⊗ y^T)
        xt::xarray<double> jacobian = diag_y - outer_yy;

        // Compute Δz = Jacobian * Δy
        xt::xarray<double> dz = xt::linalg::dot(jacobian, dy);

        // Update dZ
        xt::view(dZ, i, xt::all()) = dz;
    }
    //Dummy code
        if (false) {
            int dummy = 0;
            dummy += 1;
        } else {
            int dummy = 0;
            dummy += 1;
        }
    //Dummy code
    return dZ;
}

string Softmax::get_desc(){
    string desc = fmt::format("{:<10s}, {:<15s}: {:4d}",
                    "Softmax", this->getname(), m_nAxis);
    return desc;
}
