//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_dct_proc.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : discrete_cosine_transform related codes (proc)
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#define _USE_MATH_DEFINES
#include <cmath>
#include "jpg_dct.hpp"


//*** FUNCTION *****************************************************************
// procPrev
void JPG_DCT::procPrev()
{
    // basic
    JPG_UNIT::procPrev();

    // for the first mcu
    static bool flag = 1;
    if (flag) {
        // clear flag
        flag = 0;

        // initialize m_datCoeTsf08
        for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
            for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                double datAmpCoeY = idxY == 0 ? sqrt(1.0 / JPG_SIZE_BLK) : sqrt(2.0 / JPG_SIZE_BLK);
                (*m_datCoeTsf08)[idxY][idxX] = datAmpCoeY * cos(M_PI * (2 * idxX + 1) * idxY / (2 * JPG_SIZE_BLK));
                if (m_cfg->enmProc == (int)jpg_enmProc_t::HARDWARE)
                    (*m_datCoeTsf08)[idxY][idxX] = jpg_getDatRound((*m_datCoeTsf08)[idxY][idxX], JPG_DCT_DATA_DCT_FRC_WD);
            }
        }

        // initialize m_datCoeQtzInv
        for (int idxChn = 0; idxChn < JPG_NUMB_CHN; ++idxChn) {
            for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                    int idxLaC = idxChn == 0 ? 0 : 1;
                    (*m_datCoeQtzInv)[idxChn][idxY][idxX] = 1.0 / jpg_m_datCoeQtz[idxLaC][idxY][idxX];
                    if (m_cfg->enmProc == (int)jpg_enmProc_t::HARDWARE)
                        (*m_datCoeQtzInv)[idxChn][idxY][idxX] = jpg_getDatRound((*m_datCoeQtzInv)[idxChn][idxY][idxX], JPG_DATA_QTZ_FRAC_WD);
                }
            }
        }
    }

    //// for the first mcu in each frame
    //if (m_cfg->idxMbX == 0 && m_cfg->idxMbY == 0) {
    //    //...
    //}

    // for each mcu
    {
        // upscale
        switch ((jpg_enmFormat_t)m_cfg->enmFormat) {
        case jpg_enmFormat_t::YUV420:
            memcpy(*m_true_datOriMb, *m_datOriMb, sizeof(*m_datOriMb));
        break;
        case jpg_enmFormat_t::YUV422:
            for (int idxChn = 0; idxChn < JPG_NUMB_CHN; ++idxChn) {
                if (idxChn == 0) {
                    memcpy(&(*m_true_datOriMb)[idxChn], &(*m_datOriMb)[idxChn], sizeof((*m_datOriMb)[idxChn]));
                }
                else {
                    for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                        memcpy(&(*m_true_datOriMb)[idxChn][(idxY << 1)    ], &(*m_datOriMb)[idxChn][idxY], sizeof((*m_datOriMb)[idxChn][idxY]));
                        memcpy(&(*m_true_datOriMb)[idxChn][(idxY << 1) + 1], &(*m_datOriMb)[idxChn][idxY], sizeof((*m_datOriMb)[idxChn][idxY]));
                    }
                }
            }
        break;
        }
    }
}

// procCore
void JPG_DCT::procCore()
{
    // mcu entry
    if ((jpg_enmModRun_t)m_cfg->enmModRun == jpg_enmModRun_t::ENC) {
        procCoreMbFt();
    }
        procCoreMbBt();
}

// procCoreMbFtPractice
void JPG_DCT::procCoreMbFtPractice()
{
    // INPUT
    // m_cfg->numChn  : number     of  channel (Y, U, V)
    // m_cfg->enmProc : enumerator for process (software, hardware)
    // m_true_datOriMb: value      of  the original    data of  the current MB
    // m_datCoeTsf08  : value      of  the coefficient data for DCT
    // m_datCoeQtzInv : value      of  the coefficient data for inverse quantization

    // OUTPUT
    // m_datCoeMb: value of the coefficient results of the current MB
}

// procCoreMbBtPractice
void JPG_DCT::procCoreMbBtPractice()
{
    // INPUT
    // m_cfg->numChn : number     of  channel
    // m_cfg->enmProc: enumerator for process
    // m_datCoeMb    : value      of  the coefficient results of  the current MB
    // m_datCoeTsf08 : value      of  the coefficient data    for DCT
    // m_datCoeQtz   : value      of  the coefficient data    for quantization

    // OUTPUT
    // m_true_datRecMb: value of the reconstructed data of the current MB
}

// procPost
void JPG_DCT::procPost()
{
    // basic
    JPG_UNIT::procPost();

    //// for the first mcu
    //static bool flag = 1;
    //if (flag) {
    //    // clear flag
    //    flag = 0;

    //    //...
    //}

    //// for the first mcu in each frame
    //if (m_cfg->idxMbX == 0 && m_cfg->idxMbY == 0) {
    //    //...
    //}

    // for each mcu
    {
        // downscale
        switch ((jpg_enmFormat_t)m_cfg->enmFormat) {
        case jpg_enmFormat_t::YUV420:
            memcpy(*m_datRecMb, *m_true_datRecMb, sizeof(*m_datRecMb));
        break;
        case jpg_enmFormat_t::YUV422:
            for (int idxChn = 0; idxChn < JPG_NUMB_CHN; ++idxChn) {
                if (idxChn == 0) {
                    memcpy(&(*m_datRecMb)[idxChn], &(*m_true_datRecMb)[idxChn], sizeof((*m_datRecMb)[idxChn]));
                }
                else {
                    for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                        memcpy(&(*m_datRecMb)[idxChn][idxY], &(*m_true_datRecMb)[idxChn][idxY << 1], sizeof((*m_datRecMb)[idxChn][idxY]));
                    }
                }
            }
        break;
        }

        // dump
        m_dmp->setDatRecFrame(*m_cfg, *m_datRecMb);
    }
}
