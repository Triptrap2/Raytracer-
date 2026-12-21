#ifndef GTRANSFORM_H
#define GTRANSFORM_H

#include "./vector.h"
#include "./matrix.h"
#include "ray.hpp"

namespace SRT{
    //direction flag vals
    constexpr bool fwd_tfm = true;
    constexpr bool bwd_tfm = false;

    class gtfm{
        public:
            //const & dest
            gtfm();
            ~gtfm();

            gtfm(const SMatrix2<double> &fwd, const SMatrix2<double> &bwd);

            //func to scale, translate and rotate
            void set_tfm(
                const SVec<double> &translation,
                const SVec<double> &rotation,
                const SVec<double> &scale);

            SMatrix2<double> get_fwd();
            SMatrix2<double> get_bwd();

            //func to apply transform
            SRT::ray apply(const SRT::ray &ipray, bool dirflag);
            SVec<double> apply(const SVec<double> &ipvector, bool dirflag);

            //overloading operators
            friend gtfm operator* (const SRT::gtfm &lhs, const SRT::gtfm &rhs);

            //overloading assignment operator
            gtfm operator = (const gtfm &rhs);

            //function to print transform matrix 
            void printMatrix(bool dirflag);

            //func to allow printing vectors 

            static void printVector(const SVec<double> &vector);
        private:
            void print(const SMatrix2<double> &matrix);

            SMatrix2<double> m_fwdtfm {4,4};
            SMatrix2<double> m_bwdtfm {4,4};
    };
}

#endif