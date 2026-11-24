//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_dct_ft.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : discrete_cosine_transform related codes (proc)
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#include "jpg_dct.hpp"


//*** FUNCTION *****************************************************************
// procCoreMcuFT
void JPG_DCT::procCoreMcuFT()
{
    // variables
    double datCoeFT1D[JPG_SIZE_BLK][JPG_SIZE_BLK];
    double datCoeFT2D[JPG_SIZE_BLK][JPG_SIZE_BLK];

    // main loop
    for (int idxChn = 0; idxChn < m_cfg->numChn; ++idxChn) {
        int idxSubEndX = idxChn == 0 ? 1 : 0;
        int idxSubEndY = ((idxChn == 0) || ((jpg_enmFormat_t)m_cfg->enmFormat == jpg_enmFormat_t::YUV422)) ? 1 : 0;
        for (int idxSubY = 0; idxSubY <= idxSubEndY; ++idxSubY) {
            for (int idxSubX = 0; idxSubX <= idxSubEndX; ++idxSubX) {
                // forward transform 1d
                for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                    for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                        datCoeFT1D[idxX][idxY] = 0;
                        for (int idxM = 0; idxM < JPG_SIZE_BLK; ++idxM) {
                            datCoeFT1D[idxX][idxY] += (*m_datCoeTsf08)[idxX][idxM]
                                *                     (     (jpg_coe_t)(*m_true_datOriMcu)[idxChn][idxSubY * JPG_SIZE_BLK + idxY][idxSubX * JPG_SIZE_BLK + idxM]
                                                        -   JPG_DATA_PXL_HALF
                                                      )
                            ;
                        }
                        if (m_cfg->enmProc == (int)jpg_enmProc_t::HARDWARE)
                            datCoeFT1D[idxX][idxY] = round(datCoeFT1D[idxX][idxY]);
                    }
                }

                // forward transform 2d
                for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                    for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                        datCoeFT2D[idxX][idxY] = 0;
                        for (int idxM = 0; idxM < JPG_SIZE_BLK; ++idxM)
                            datCoeFT2D[idxX][idxY] += (*m_datCoeTsf08)[idxX][idxM] * datCoeFT1D[idxY][idxM];
                        if (m_cfg->enmProc == (int)jpg_enmProc_t::HARDWARE)
                            datCoeFT2D[idxX][idxY] = round(datCoeFT2D[idxX][idxY]);
                    }
                }

                // save data
                for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                    for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                        (*m_datCoeMcu)[idxChn][idxSubY * JPG_SIZE_BLK + idxY][idxSubX * JPG_SIZE_BLK + idxX]
                            = (idxY == 0) && (idxX == 0)
                            ? JPG_FUNC_CLP(JPG_DATA_COE_MIN_DC, JPG_DATA_COE_MAX_DC, round(datCoeFT2D[idxY][idxX] * (*m_datCoeQtzInv)[idxChn][idxY][idxX]))
                            : JPG_FUNC_CLP(JPG_DATA_COE_MIN_AC, JPG_DATA_COE_MAX_AC, round(datCoeFT2D[idxY][idxX] * (*m_datCoeQtzInv)[idxChn][idxY][idxX]))
                        ;
                    }
                }
            }
        }
    }
}
