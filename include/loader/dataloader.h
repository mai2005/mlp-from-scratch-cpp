#ifndef DATALOADER_H
#define DATALOADER_H
#include "tensor/xtensor_lib.h"
#include "loader/dataset.h"

using namespace std;

template<typename DType, typename LType>
class DataLoader{
public:
    
private:
    Dataset<DType, LType>* ptr_dataset;
    int batch_size;
    bool shuffle;
    bool drop_last;
    /*TODO: add more member variables to support the iteration*/
    xt::xarray<unsigned long> indices;
    int numberBatch;
    int lastbatch_size;
    int m_seed;

public:
    DataLoader(Dataset<DType, LType>* ptr_dataset,
            int batch_size,
            bool shuffle=true,
            bool drop_last=false,
            int seed=-1)
    {
        /*TODO: Add your code to do the initialization */
        this->m_seed = seed;
        this->batch_size = batch_size;
        this->shuffle = shuffle;
        this->drop_last = drop_last;
        this->ptr_dataset = ptr_dataset;
        this->indices = xt::arange<unsigned long>(ptr_dataset->len());
        if (shuffle) 
        {
            if (this->m_seed >= 0)
            {
                xt::random::seed(this->m_seed);
                xt::random::shuffle(this->indices);
            }
            else
                xt::random::shuffle(this->indices);
        }
        this->numberBatch = this->ptr_dataset->len()/this->batch_size;
        this->lastbatch_size = this->batch_size;
        if (!this->drop_last && this->ptr_dataset->len() % this->batch_size != 0) 
            this->lastbatch_size += this->ptr_dataset->len() % this->batch_size;
    }

    virtual ~DataLoader(){}
    
    /////////////////////////////////////////////////////////////////////////
    // The section for supporting the iteration and for-each to DataLoader //
    /// START: Section                                                     //
    /////////////////////////////////////////////////////////////////////////
    
    /*TODO: Add your code here to support iteration on batch*/
    class Iterator{
    private:
        DataLoader<DType, LType>* loader;
        int currentBatch;
        
    public:
        Iterator(DataLoader<DType, LType>* loader, int currentBatch)  
        {
            this->loader = loader;
            this->currentBatch = currentBatch;
        }

        bool operator!=(const Iterator& other) const 
        {
            return this->currentBatch != other.currentBatch;
        }

        Iterator &operator++() 
        {
            this->currentBatch++;
            return *this;
        }

        Iterator operator++(int)
        {
            Iterator temp = *this;
            ++*this;
            return temp;
        }

        Batch<DType, LType> operator*()
        {
            size_t start = this->currentBatch * loader->batch_size;
            size_t end_index = start + loader->batch_size;
            if (this->currentBatch == loader->numberBatch-1)
                end_index = start + loader->lastbatch_size;

            auto data_shape = this->loader->ptr_dataset->get_data_shape();  
            data_shape[0] = end_index-start;
            xt::xarray<DType> data_batch = xt::empty<DType>(data_shape);

            xt::xarray<LType> label_batch;
            if (this->loader->ptr_dataset->get_label_shape().empty() != 1) 
            {
                auto label_shape = this->loader->ptr_dataset->get_label_shape(); 
                label_shape[0] = end_index-start;
                label_batch = xt::empty<LType>(label_shape);
            }
            else 
                label_batch = this->loader->ptr_dataset->getitem(this->loader->indices(start)).getLabel();
            for (size_t i = start; i < end_index; i++) 
            {
                xt::xarray<DType> data_row = this->loader->ptr_dataset->getitem(this->loader->indices(i)).getData();
                xt::view(data_batch, i-start, xt::all()) = data_row;

                if (this->loader->ptr_dataset->get_label_shape().empty() != 1)
                {
                    xt::xarray<LType> label_row = this->loader->ptr_dataset->getitem(this->loader->indices(i)).getLabel();
                    xt::view(label_batch, i-start, xt::all()) = label_row;
                } 
            }

            return Batch<DType, LType>(data_batch, label_batch);
        }
    };

    Iterator begin() 
    {
        if (this->ptr_dataset->len()<this->batch_size)
            return Iterator(nullptr, 0);
        return Iterator(this, 0);
    }

    Iterator end() 
    {
        return Iterator(this, this->numberBatch);
    }
    /////////////////////////////////////////////////////////////////////////
    // The section for supporting the iteration and for-each to DataLoader //
    /// END: Section                                                       //
    /////////////////////////////////////////////////////////////////////////
};


#endif /* DATALOADER_H */

