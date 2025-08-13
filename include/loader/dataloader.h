/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cppFiles/file.h to edit this template
 */

/* 
 * File:   dataloader.h
 * Author: ltsach
 *
 * Created on September 2, 2024, 4:01 PM
 */
    
#ifndef DATALOADER_H
#define DATALOADER_H
#include "list/listheader.h"
#include "tensor/xtensor_lib.h"
#include "loader/dataset.h"

using namespace std;

template<typename DType, typename LType>
class DataLoader{
public:
    class Iterator; // Forward declaration

private:
    Dataset<DType, LType>* ptr_dataset;
    int batch_size;
    bool shuffle;
    bool drop_last;
    int m_seed;

    static const int ONE = 1;
    static const int ZERO = 0;

    int dataset_size;
    int batch_index;
    int num_batches;
    xt::xarray<int> array_index;

public:
    DataLoader(Dataset<DType, LType>* ptr_dataset,
            int batch_size,
            bool shuffle=true,
            bool drop_last=false,
            int seed = -1){
        this->ptr_dataset = ptr_dataset;
        this->batch_size = batch_size;
        this->shuffle = shuffle;
        this->drop_last = drop_last;
        this->m_seed = seed;
        batch_index = ZERO;
        dataset_size = ptr_dataset->len();

        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code

        if (batch_size > dataset_size) {
            num_batches = ZERO;
        } else if (batch_size > dataset_size / 2) {
            num_batches = ONE;
        } else {
            num_batches = dataset_size / batch_size;
        }

        // Shuffle
        array_index = xt::arange<int>(dataset_size);
        if (shuffle) {
            if (m_seed >= 0) {
                xt::random::seed(m_seed);
                xt::random::shuffle(array_index);
            } else {
                xt::random::shuffle(array_index);
            }
        }
    }
    virtual ~DataLoader(){}
    int get_num_batches() const { return num_batches; }
    int get_dataset_size() const { return dataset_size; }
    /////////////////////////////////////////////////////////////////////////
    // The section for supporting the iteration and for-each to DataLoader //
    /// START: Section                                                     //
    /////////////////////////////////////////////////////////////////////////
    
    Iterator end() {

        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code

        return Iterator(this, num_batches);
    }

    Iterator begin() {
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code
        
        return Iterator(this, ZERO);
    }

    class Iterator {
    private:
        DataLoader<DType, LType>* loader;
        int index;

    public:
        Iterator(DataLoader<DType, LType>* loader, int index) {
        this->loader = loader;
        this->index = index;
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code
        }

        Iterator& operator=(const Iterator& iterator) {
        this->loader = iterator.loader;
        this->index = iterator.index;
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code
        return *this;
        }

        Iterator operator++(int) {
        Iterator temp = *this;
        ++(*this);
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code
        return temp;
        }

        Iterator& operator++() {
        index += ONE;
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code
        return *this;
        }


        bool operator!=(const Iterator& other) const {
        return this->index != other.index;
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code
        }

        Batch<DType, LType> operator*() const {
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code

        int batch_size = loader->batch_size;
        int batch_index = index * batch_size;
        int dataset_size = loader->dataset_size;

        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code

        if (index == loader->num_batches - ONE && !loader->drop_last) {
            batch_size = dataset_size - batch_index;  
        }

        xt::svector<unsigned long> data_shape = loader->ptr_dataset->get_data_shape();
        xt::svector<unsigned long> label_shape = loader->ptr_dataset->get_label_shape();
        
        xt::svector<unsigned long> batched_data_shape(data_shape.begin(), data_shape.end());
        xt::svector<unsigned long> batched_label_shape(label_shape.begin(), label_shape.end());

        if (!data_shape.empty()) {
            batched_data_shape[ZERO] = batch_size;
        }
        if (!label_shape.empty()) {
            batched_label_shape[ZERO] = batch_size;
        }

        // Create containers 
        xt::xarray<DType> batch_data;
        xt::xarray<LType> batch_labels;

        // Only initialize data if data_shape is not empty
        if (!data_shape.empty()) {
            batch_data = xt::xarray<DType>(batched_data_shape);
        } else {
            batch_data = xt::xarray<DType>();
        }

        // Only initialize labels if label_shape is not empty
        if (!label_shape.empty()) {
            batch_labels = xt::xarray<LType>(batched_label_shape);
        } else {
            batch_labels = xt::xarray<LType>();
        }

        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code

        // Populate batch 
        int i = ZERO;
        while (i < batch_size) {
            int data_index = ZERO;

            if (loader->shuffle) {
            data_index = loader->array_index(batch_index + i);  
            } else {
            data_index = batch_index + i;  
            }

            if (data_index >= dataset_size) {
                throw std::out_of_range("Index is out of range!");
            }

            DataLabel<DType, LType> data_label = loader->ptr_dataset->getitem(data_index);  // Get data-label 

            // Assign data to batch only if data_shape is not empty
            if (!data_shape.empty()) {
                xt::view(batch_data, i) = data_label.getData();
            }

            // Assign labels to batch only if label_shape is not empty
            if (!label_shape.empty()) {
                xt::view(batch_labels, i) = data_label.getLabel();
            }  
            i += ONE;
        }
        
        //Dummy code
        if (false) {
            int dummy = ZERO;
            dummy += ONE;
        } else {
            int dummy = ZERO;
            dummy += ONE;
        }
        //Dummy code

        return Batch<DType, LType>(batch_data, batch_labels);
        }
    };
    
    /////////////////////////////////////////////////////////////////////////
    // The section for supporting the iteration and for-each to DataLoader //
    /// END: Section                                                       //
    /////////////////////////////////////////////////////////////////////////
};


#endif /* DATALOADER_H */

