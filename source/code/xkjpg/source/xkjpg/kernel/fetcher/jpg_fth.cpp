//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_fth.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : fetcher related codes
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#include "jpg_fth.hpp"


//*** FUNCTION *****************************************************************
// connect
void JPG_FTH::connect(
jpg_pxl_t (*datOriFrame)[JPG_NUMB_CHN][JPG_SIZE_FRAME_MAX_Y][JPG_SIZE_FRAME_MAX_X])
{
    m_datOriFrame = datOriFrame ;
}

// cpyDatOriMb
void JPG_FTH::cpyDatOriMb(jpg_pxl_t dat[JPG_SIZE_MB][JPG_SIZE_MB],
const jpg_cfg_t &cfg, int idxChn)
{
    int datShf = idxChn == 0 ? 0 : JPG_DATA_SHIFT_CH;
    for (int j = 0; j < cfg.sizMb >> datShf; ++j)
        memcpy(dat[j], &(*m_datOriFrame)[idxChn][cfg.idxMbY * (cfg.sizMb >> datShf) + j][cfg.idxMbX * (cfg.sizMb >> datShf)], sizeof(jpg_pxl_t) * (cfg.sizMb >> datShf));
}
