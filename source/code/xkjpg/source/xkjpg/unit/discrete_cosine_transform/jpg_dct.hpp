//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_dct.hpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : discrete_cosine_transform related headers
    //
//------------------------------------------------------------------------------

#ifndef __JPG_DCT_HPP__
#define __JPG_DCT_HPP__

//*** INCLUDE ******************************************************************
    #include "jpg_unit.hpp"


//*** DEFINE *******************************************************************
    #define JPG_DCT_DATA_DCT_FRC_WD    8


//*** CLASS ********************************************************************
// JPG_DCT
class JPG_DCT: public JPG_UNIT
{
public:
    // connection
        JPG_UNIT *m_h_d;
//--- PRIVATE TABLE --------------------
private:


//--- PRIVATE VARIABLE -----------------
private:
    // pixel (ori)
        ///                         value of the original data of the current MB
        ///                         [channel     ][idx y      ][idx x      ]
        jpg_pxl_t (*m_true_datOriMb)[JPG_NUMB_CHN][JPG_SIZE_MB][JPG_SIZE_MB];

    // pixel (rec)
        ///                         value of the reconstructed data of the current MB
        ///                         [channel     ][idx y      ][idx x      ]
        jpg_pxl_t (*     m_datRecMb)[JPG_NUMB_CHN][JPG_SIZE_MB][JPG_SIZE_MB];
        jpg_pxl_t (*m_true_datRecMb)[JPG_NUMB_CHN][JPG_SIZE_MB][JPG_SIZE_MB];

    // transformation (tsf)
        ///                    value of the coefficient data for DCT
        ///                    [idx y       ][idx x       ]
        double (*m_datCoeTsf08)[JPG_SIZE_BLK][JPG_SIZE_BLK];

    // transformation (qtz)
        ///                     value of the coefficient data for quantization
        ///                     [channel     ][idx y       ][idx x       ]
        double (*m_datCoeQtzInv)[JPG_NUMB_CHN][JPG_SIZE_BLK][JPG_SIZE_BLK];


//--- PRIVATE FUNCTION -----------------
private:
    // load
        virtual void loadPipe();
        //virtual void loadFile();
        //virtual void loadRand();

    // process
        virtual void procPrev();
        virtual void procCore();
                void procCoreMbFt        ();
                void procCoreMbFtPractice();
                void procCoreMbBt        ();
                void procCoreMbBtPractice();
        virtual void procPost();

    // dump
        virtual void dumpFile();
                void dumpDatRecMb(int idxChn); bool m_dumpDatRecMbFlg[3] = {0}; FILE *m_dumpDatRecMbFpt[3];


//--- PUBLIC FUNCTION ------------------
public:
    // basic
        JPG_DCT();
        ~JPG_DCT();
        virtual void connect(jpg_cfg_t &cfg, JPG_FTH &fth, JPG_DMP &dmp, JPG_UNIT &h_d);


//--- PUBLIC INLINE --------------------
public:
    //...
};

#endif /* __JPG_DCT_HPP__ */
