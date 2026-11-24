//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_dct_bt.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : discrete_cosine_transform related codes (proc)
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#include "jpg_dct.hpp"


//*** FUNCTION *****************************************************************
// procCoreMcuBT
void JPG_DCT::procCoreMcuBT()
{
    // variables
    double datCoeBT1D[JPG_SIZE_BLK][JPG_SIZE_BLK];
    double datCoeBT2D[JPG_SIZE_BLK][JPG_SIZE_BLK];

    // main loop
    for (int idxChn = 0; idxChn < m_cfg->numChn; ++idxChn) {
        int idxSubEndX = idxChn == 0 ? 1 : 0;
        int idxSubEndY = ((idxChn == 0) || ((jpg_enmFormat_t)m_cfg->enmFormat == jpg_enmFormat_t::YUV422)) ? 1 : 0;
        int idxLaC = idxChn == 0 ? 0 : 1;
        for (int idxSubY = 0; idxSubY <= idxSubEndY; ++idxSubY) {
            for (int idxSubX = 0; idxSubX <= idxSubEndX; ++idxSubX) {
                // forward transform 1d
                for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                    for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                        datCoeBT1D[idxX][idxY] = 0;
                        for (int idxM = 0; idxM < JPG_SIZE_BLK; ++idxM) {
                            datCoeBT1D[idxX][idxY] += (*m_datCoeTsf08)[idxM][idxX]
                                *                     (*m_datCoeMcu)[idxChn][idxSubY * JPG_SIZE_BLK + idxY][idxSubX * JPG_SIZE_BLK + idxM]
                                *                      jpg_m_datCoeQtz[idxLaC][idxY][idxM]
                            ;
                        }
                        if (m_cfg->enmProc == (int)jpg_enmProc_t::HARDWARE)
                            datCoeBT1D[idxX][idxY] = round(datCoeBT1D[idxX][idxY]);
                    }
                }

                // forward transform 2d
                for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                    for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                        datCoeBT2D[idxX][idxY] = 0;
                        for (int idxM = 0; idxM < JPG_SIZE_BLK; ++idxM)
                            datCoeBT2D[idxX][idxY] += (*m_datCoeTsf08)[idxM][idxX] * datCoeBT1D[idxY][idxM];
                        if (m_cfg->enmProc == (int)jpg_enmProc_t::HARDWARE)
                            datCoeBT2D[idxX][idxY] = round(datCoeBT2D[idxX][idxY]);
                    }
                }

                // save data
                for (int idxY = 0; idxY < JPG_SIZE_BLK; ++idxY) {
                    for (int idxX = 0; idxX < JPG_SIZE_BLK; ++idxX) {
                        (*m_true_datRecMcu)[idxChn][idxSubY * JPG_SIZE_BLK + idxY][idxSubX * JPG_SIZE_BLK + idxX] =
                            JPG_FUNC_CLP(0, JPG_DATA_PXL_MAX, round(datCoeBT2D[idxY][idxX] + JPG_DATA_PXL_HALF));
                    }
                }
            }
        }
    }
}
