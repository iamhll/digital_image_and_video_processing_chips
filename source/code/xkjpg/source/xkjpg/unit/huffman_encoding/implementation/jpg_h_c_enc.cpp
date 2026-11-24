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
// procCoreEnc
void JPG_H_C::procCoreEnc(int idxChn, int numRle)
{
    for (int idxRle = 0; idxRle < numRle; ++idxRle) {
        int idxLaC    = idxChn == 0 ? 0 : 1;
        int enmCoe    = (int)(idxRle == 0 ? jpg_enmCoe_t::DC : jpg_enmCoe_t::AC);
        int datSymbol = (*m_datSymbolBlk)[idxChn][idxRle];
        int datRes    = (*m_datResBlk   )[idxChn][idxRle];
        int sizRes    = datSymbol % (1 << JPG_H_C_DATA_SYMBOL_SIZ_WD);
        int sizPrefix = (*m_sizPrefixLut)[enmCoe][idxLaC][datSymbol];
        int datPrefix = (*m_datPrefixLut)[enmCoe][idxLaC][datSymbol];
        int datBit    = sizPrefix + sizRes;
        int numBit    = (datPrefix << sizRes) + datRes;
        addBody(numBit, datBit);
    }
}
