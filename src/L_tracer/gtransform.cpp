#include "./gtransform.hpp"

//const and desr
SRT::gtfm::gtfm(){
    //set forward and backward transform to identity matrices
    m_fwdtfm.SetToIdentity();
    m_bwdtfm.SetToIdentity();
}

SRT::gtfm::~gtfm(){}

//const from pair of matrices

SRT::gtfm::gtfm(const SMatrix2<double>&fwd, const SMatrix2<double> &bwd){
    //verifying inputs
    if((fwd.GetNumRows()!= 4) || (fwd.GetNumCols() !=4) || (bwd.GetNumRows() != 4) || (bwd.GetNumCols() !=4)){
        throw std::invalid_argument("Inputs are not 4x4 valid | Cannot contruct gtfm");
    }
    m_fwdtfm = fwd;
    m_bwdtfm = bwd;
}

//func to set transform 

void SRT::gtfm::set_tfm(const SVec<double> &translation, const SVec<double> &rotation, const SVec<double> &scale){
    //define matrix for each component of transform
    SMatrix2<double> tMat{4,4};
    SMatrix2<double> rMat_x{4,4};
    SMatrix2<double> rMat_y{4,4};
    SMatrix2<double> rMat_z{4,4};
    SMatrix2<double> sMat{4,4};    

    //set to identity
    tMat.SetToIdentity();
    rMat_x.SetToIdentity();
    rMat_y.SetToIdentity();
    rMat_z.SetToIdentity();
    sMat.SetToIdentity();

    //populate them with values

    //translation
    tMat.SetElement(0,3,translation.GetElement(0));
    tMat.SetElement(1,3, translation.GetElement(1));
    tMat.SetElement(2,3, translation.GetElement(2));

    //rotation
    rMat_z.SetElement(0,0,cos(rotation.GetElement(2)));
    rMat_z.SetElement(0,1, sin(rotation.GetElement(2)));
    rMat_z.SetElement(1,0, -sin(rotation.GetElement(2)));
    rMat_z.SetElement(1,1, cos(rotation.GetElement(2)));

    rMat_y.SetElement(0,0,cos(rotation.GetElement(1)));
    rMat_y.SetElement(0,2, -sin(rotation.GetElement(1)));
    rMat_y.SetElement(2,0, sin(rotation.GetElement(1)));
    rMat_y.SetElement(2,2, cos(rotation.GetElement(1)));
    
    rMat_x.SetElement(1,1,cos(rotation.GetElement(0)));
    rMat_x.SetElement(1,2, sin(rotation.GetElement(0)));
    rMat_x.SetElement(2,1, -sin(rotation.GetElement(0)));
    rMat_x .SetElement(2,2, cos(rotation.GetElement(0)));

    //scale
    sMat.SetElement(0,0, scale.GetElement(0));
    sMat.SetElement(1,1, scale.GetElement(1));
    sMat.SetElement(2,2, scale.GetElement(2));

    //combine giving final matrix 4x4

    m_fwdtfm = tMat * sMat * rMat_x * rMat_y * rMat_z;

    //compute backward trnsform

    m_bwdtfm = m_fwdtfm;
    m_bwdtfm.Inverse();
    }

    SMatrix2<double> SRT::gtfm::get_fwd(){
        return m_fwdtfm;
    }
    SMatrix2<double> SRT::gtfm::get_bwd(){
        return m_bwdtfm;
    }

    //func to apply transform

    SRT::ray SRT::gtfm::apply(const SRT::ray &ipray, bool dirflag){
        SRT::ray opray;

        if(dirflag){
            opray.m_point1 = this -> apply(ipray.m_point1, dirflag);
            opray.m_point2  = this -> apply(ipray.m_point2, dirflag);
            opray.m_lab = opray.m_point2 - opray.m_point1;
        }
        else{
            opray.m_point1 = this -> apply(ipray.m_point1, dirflag);
            opray.m_point2 = this -> apply(ipray.m_point2, dirflag);
            opray.m_lab  = opray.m_point2 - opray.m_point1;
        }
        return opray;
    }
    SVec<double> SRT::gtfm::apply(const SVec<double> &ipVector, bool dirflag){
        //convert ipvector into 4 element vector

        std::vector<double> tmpData{ipVector.GetElement(0), ipVector.GetElement(1), ipVector.GetElement(2), 1.0};
        SVec<double> tmpVector{tmpData};

        SVec<double> resVector;

        if(dirflag){
            //apply fwd transform
            resVector = m_fwdtfm * tmpVector;
        }
        else{
            resVector = m_bwdtfm * tmpVector;
        }

        SVec<double>opVector{std::vector<double> { resVector.GetElement(0), resVector.GetElement(1), resVector.GetElement(2) }};

        return opVector;
}

//overload operators

namespace SRT{
    SRT:: gtfm operator* (const SRT::gtfm &lhs, const SRT::gtfm &rhs){
        //form product of 2 forward transforms
        SMatrix2<double> fwdres = lhs.m_fwdtfm* rhs.m_fwdtfm;

        //compute backward transform as inverse of forward transform 
        SMatrix2<double> bwdres = fwdres;
        bwdres.Inverse();

        //form final res
        SRT::gtfm res(fwdres, bwdres);

        return res;
    }
}

//overload assignment operator 

SRT::gtfm SRT::gtfm::operator = (const SRT::gtfm &rhs){
    //dont asssign to ourself

    if(this != &rhs){
        m_fwdtfm = rhs.m_fwdtfm;
        m_bwdtfm = rhs.m_bwdtfm;
    }
    return *this;
}

void SRT::gtfm::printMatrix(bool dirflag){
    if(dirflag){
        print(m_fwdtfm);
    }
    else{
        print(m_bwdtfm);
    }
}

void SRT::gtfm::print(const SMatrix2<double>&matrix){
    int nRows = matrix.GetNumRows();
    int nCols = matrix.GetNumCols();
    
    for(int r = 0; r < nRows; ++r){
        for(int c = 0; c<nCols; ++c){
            std::cout << std::fixed << std::setprecision(3) << matrix.GetElement(r, c) << " ";
        }
        std::cout << std::endl;
    }
}

//func to print vectors

void SRT::gtfm::printVector(const SVec<double> &ipVector){
    int nRows = ipVector.GetNumDims();
    for(int r = 0; r< nRows; ++r){
        std::cout << std::fixed << std::setprecision(3) << ipVector.GetElement(r) << std::endl;
    }
}
