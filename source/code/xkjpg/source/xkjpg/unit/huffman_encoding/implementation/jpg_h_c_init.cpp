//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_h_c_proc.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : huffman_encoding related codes (proc)
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#include "jpg_h_c.hpp"


//*** FUNCTION *****************************************************************
// procPrev
void JPG_H_C::procPrevIni()
{
    memset(*m_numBitDict, 0, sizeof(*m_numBitDict));
    memset(*m_datBitDict, 0, sizeof(*m_datBitDict));
    for (int idxCoeType = 0; idxCoeType < (int)jpg_enmCoe_t::NUMB; ++idxCoeType) {
        for (int idxLaC = 0; idxLaC < m_cfg->numLaC; ++idxLaC) {
            int idxSymbolDht = 0;
            int datBitTemp   = 0;
            for (int idxLengthDht = 0; idxLengthDht < JPG_H_C_SIZE_CODE_MAX; ++idxLengthDht) {
                int nBits        = idxLengthDht + 1;
                int numSymbol    = jpg_m_numSymbolDht[idxCoeType][idxLaC][idxLengthDht];
                int numSymbolcnt = 0;
                for (numSymbolcnt = 0;numSymbolcnt < numSymbol; ++numSymbolcnt) {
                    int enmCoeCat = jpg_m_datSymbolDht[idxCoeType][idxLaC][idxSymbolDht];
                    (*m_numBitDict)[idxCoeType][idxLaC][enmCoeCat] = nBits;
                    (*m_datBitDict)[idxCoeType][idxLaC][enmCoeCat] = datBitTemp;
                    datBitTemp++;
                    idxSymbolDht++;
                }
                datBitTemp = datBitTemp << 1;
            }
        }
    }
}
