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
// procPrevIni
void JPG_H_C::procPrevIni()
{
    memset(*m_sizPrefixLut, 0, sizeof(*m_sizPrefixLut));
    memset(*m_datPrefixLut, 0, sizeof(*m_datPrefixLut));
    for (int enmCoe = 0; enmCoe < (int)jpg_enmCoe_t::NUMB; ++enmCoe) {
        for (int idxLaC = 0; idxLaC < m_cfg->numLaC; ++idxLaC) {
            int idxSymbol = 0;
            int datPrefix = 0;
            for (int idxDht = 0; idxDht < JPG_H_C_SIZE_DHT_MAX; ++idxDht) {
                int sizPrefix    = idxDht + 1;
                int numSymbolSub = jpg_m_numSymbolDht[enmCoe][idxLaC][idxDht];
                for (int idxSymbolSub = 0; idxSymbolSub < numSymbolSub; ++idxSymbolSub) {
                    int datSymbol = jpg_m_datSymbolDht[enmCoe][idxLaC][idxSymbol];
                    (*m_sizPrefixLut)[enmCoe][idxLaC][datSymbol] = sizPrefix;
                    (*m_datPrefixLut)[enmCoe][idxLaC][datSymbol] = datPrefix;
                    datPrefix++;
                    idxSymbol++;
                }
                datPrefix = datPrefix << 1;
            }
        }
    }
}
