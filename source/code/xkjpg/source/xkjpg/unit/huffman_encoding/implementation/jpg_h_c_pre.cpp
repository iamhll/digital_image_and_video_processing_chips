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
// procCorePre
int JPG_H_C::procCorePre(int idxChn)
{
    int idxCoe     = 0;
    int numZeroRun = 0;
    for (int idxZigZag = 0; idxZigZag < JPG_NUMB_PXL_BLK; ++idxZigZag) {
        // DPCM
        if (idxZigZag == 0) {
            int datRes = (*m_datCoeBlkZigZag)[idxChn][idxZigZag] - m_datCoeDcPrev[idxChn];
            int numBit = getNumBit(datRes);
            (*m_datSymbolBlk)[idxChn][idxZigZag] = numBit;
            (*m_datResBlk   )[idxChn][idxZigZag] = getDatInMinusOneComplement(datRes) & ((1 << numBit) - 1);
            idxCoe++;
            m_datCoeDcPrev[idxChn] = (*m_datCoeBlkZigZag)[idxChn][idxZigZag];
        }
        // RLE
        else {
            int datCoe = (*m_datCoeBlkZigZag)[idxChn][idxZigZag];
            int numBit = getNumBit(datCoe);
            if (datCoe == 0) {
                numZeroRun++;
            }
            else {
                for (; numZeroRun >= 16;) {
                    numZeroRun -= 16;
                    (*m_datSymbolBlk)[idxChn][idxCoe] = JPG_H_C_DATA_SYMBOL_ZRL;
                    (*m_datResBlk   )[idxChn][idxCoe] = 0;
                    idxCoe++;
                }
                (*m_datSymbolBlk)[idxChn][idxCoe] = (numZeroRun << JPG_H_C_DATA_SYMBOL_SIZ_WD) + numBit;
                (*m_datResBlk   )[idxChn][idxCoe] = getDatInMinusOneComplement(datCoe) & ((1 << numBit) - 1);
                numZeroRun = 0;
                idxCoe++;
            }
        }
    }
    if (numZeroRun > 0) {
        (*m_datSymbolBlk)[idxChn][idxCoe] = JPG_H_C_DATA_SYMBOL_EOB;
        (*m_datResBlk   )[idxChn][idxCoe] = 0;
        idxCoe++;
    }
    return idxCoe;
}
