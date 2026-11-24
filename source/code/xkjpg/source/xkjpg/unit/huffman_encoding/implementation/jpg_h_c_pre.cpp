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
int JPG_H_C::procCorePre(int idxChn)
{
    int numCoeRle = 0;
    {
        int numZeroRun = 0;
        for (int idxZigZag = 0; idxZigZag < JPG_NUMB_PXL_BLK; ++idxZigZag) {
            // DPCM
            if (idxZigZag == 0) {
                int datCoeDiff = (*m_datCoeZigZag)[idxChn][idxZigZag] - m_datCoeDcPrev[idxChn];
                int numBitCoe = getNumBit(datCoeDiff);
                (*m_enmCoeRle)[idxChn][idxZigZag] = numBitCoe;
                (*m_datCoeRle)[idxChn][idxZigZag] = getDatInMinusOneComplement(datCoeDiff)  & ((1 << numBitCoe) - 1);
                    numCoeRle++;
                m_datCoeDcPrev[idxChn] = (*m_datCoeZigZag)[idxChn][idxZigZag];
            }
            // RLE
            else {
                int datCoeAc = (*m_datCoeZigZag)[idxChn][idxZigZag];
                int numBitCoe = getNumBit(datCoeAc);
                if (datCoeAc == 0) {
                    numZeroRun++;
                }
                else {
                    for (; numZeroRun >= 16;) {
                        numZeroRun -= 16;
                        (*m_enmCoeRle)[idxChn][numCoeRle] = JPG_H_C_DATA_SYMBOL_ZRL;
                        (*m_datCoeRle)[idxChn][numCoeRle] = 0;
                        numCoeRle++;
                    }
                    (*m_enmCoeRle)[idxChn][numCoeRle] = (numZeroRun << JPG_H_C_DATA_SYMBOL_SIZ_WD) + numBitCoe;
                    (*m_datCoeRle)[idxChn][numCoeRle] = getDatInMinusOneComplement(datCoeAc) & ((1 << numBitCoe) - 1);
                    numZeroRun = 0;
                    numCoeRle++;
                }
            }
        }
        if (numZeroRun > 0) {
            (*m_enmCoeRle)[idxChn][numCoeRle] = JPG_H_C_DATA_SYMBOL_EOB;
            (*m_datCoeRle)[idxChn][numCoeRle] = 0;
            numCoeRle++;
        }
    }
    return numCoeRle;
}
