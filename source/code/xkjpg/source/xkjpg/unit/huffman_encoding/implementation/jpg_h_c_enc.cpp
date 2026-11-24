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
// procCoreMcuBT
void JPG_H_C::procCoreEnc(int idxChn, int numCoeRle)
{
    for (int idxCoeRle = 0; idxCoeRle < numCoeRle; ++idxCoeRle)
    {
        int idxLaC = idxChn == 0 ? 0 : 1;
        int enmCoe = idxCoeRle == 0 ? (int)jpg_enmCoe_t::DC : (int)jpg_enmCoe_t::AC;
        int enmCoeRle = (*m_enmCoeRle)[idxChn][idxCoeRle];
        int datCoeRle = (*m_datCoeRle)[idxChn][idxCoeRle];
        int numBitCoeRle = enmCoeRle % (1 << JPG_H_C_DATA_SYMBOL_SIZ_WD);
        int numBit = (*m_numBitDict)[enmCoe][idxLaC][enmCoeRle];
        int datBit = (*m_datBitDict)[enmCoe][idxLaC][enmCoeRle];
        numBit += numBitCoeRle;
        datBit = (datBit << numBitCoeRle) + datCoeRle;
        addBody(datBit, numBit);
    }
}
