//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_dmp.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : dumper related codes
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#include "jpg_dmp.hpp"


//*** FUNCTION *****************************************************************
// connect
void JPG_DMP::connect(
jpg_cfg_t &cfg,
jpg_pxl_t (*datRecFrame)[JPG_NUMB_CHN][JPG_SIZE_FRAME_MAX_Y][JPG_SIZE_FRAME_MAX_X])
{
    m_datRecFrame = datRecFrame ;
}

// setDatRecFrame
void JPG_DMP::setDatRecFrame(
const jpg_cfg_t cfg, const jpg_pxl_t datRecMb[JPG_NUMB_CHN][JPG_SIZE_MB][JPG_SIZE_MB])
{
    if ((jpg_enmFormat_t)cfg.enmFormat == jpg_enmFormat_t::YUV420) {
        for(int idxChn = 0; idxChn < cfg.numChn; ++idxChn) {
            int datShift = idxChn == 0 ? 0 : JPG_DATA_SHIFT_CH;
            for(int j = 0; j < cfg.sizMb >> datShift; ++j) {
                for(int i = 0; i < cfg.sizMb >> datShift; ++i)
                    (*m_datRecFrame)[idxChn][cfg.idxMbY * (cfg.sizMb >> datShift) + j][cfg.idxMbX * (cfg.sizMb >> datShift) + i] = datRecMb[idxChn][j][i];
            }
        }
    }
    else if ((jpg_enmFormat_t)cfg.enmFormat == jpg_enmFormat_t::YUV422) {
        for(int idxChn = 0; idxChn < cfg.numChn; ++idxChn) {
            int datShift = idxChn == 0 ? 0 : JPG_DATA_SHIFT_CH;
            for(int j = 0; j < (cfg.sizMb >> (datShift + 1)); ++j) {
                for(int i = 0; i < cfg.sizMb >> datShift; ++i)
                    (*m_datRecFrame)[idxChn][cfg.idxMbY * (cfg.sizMb >> datShift) + (cfg.sizMb >> (datShift + 1)) * cfg.idxMbR  + j][cfg.idxMbX * (cfg.sizMb >> datShift) + i] = datRecMb[idxChn][j + (cfg.sizMb >> (datShift + 1)) *cfg.idxMbR][i];
            }
        }
    }
}
