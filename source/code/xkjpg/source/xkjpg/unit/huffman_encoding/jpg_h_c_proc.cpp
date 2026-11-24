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
void JPG_H_C::procPrev()
{
    // basic
    JPG_UNIT::procPrev();

    static bool flag = 1;
    if (flag) {
        // clear flag
        flag = 0;
        // load quatization map in zig-zag
        for (int idxDqt = 0; idxDqt < JPG_NUMB_LAC; ++idxDqt) {
            int idxZigZag = 0;
            for (int idx = 0; idx <= (JPG_SIZE_BLK - 1) * 2; ++idx) {
                int idxX = 0;
                int idxY = 0;
                if (idx % 2) {
                    for (idxY = 0;idxY <= idx; ++idxY) {
                        idxX = idx - idxY;
                        if (idxX >= JPG_SIZE_BLK || idxY >= JPG_SIZE_BLK)
                            continue;
                        (*m_datCoeQtz   )[idxDqt][idxZigZag] = jpg_m_datCoeQtz[idxDqt][idxY][idxX];
                        (*m_datCoeQtzInv)[idxDqt][idxZigZag] = round((double)(1 << JPG_DATA_QTZ_FRAC_WD) / jpg_m_datCoeQtz[idxDqt][idxY][idxX]);
                        idxZigZag++;
                    }
                }
                else {
                    for (idxX = 0; idxX <= idx; ++idxX) {
                        idxY = idx - idxX;
                        if (idxX >= JPG_SIZE_BLK || idxY >= JPG_SIZE_BLK)
                            continue;
                        (*m_datCoeQtz   )[idxDqt][idxZigZag] = jpg_m_datCoeQtz[idxDqt][idxY][idxX];
                        (*m_datCoeQtzInv)[idxDqt][idxZigZag] = round((double)(1 << JPG_DATA_QTZ_FRAC_WD) / jpg_m_datCoeQtz[idxDqt][idxY][idxX]);
                        idxZigZag++;
                    }
                }
            }
        }

        // create huffman table
        procPrevIni();

        // dumpDatCoeQtz
        // dumpNumBitLut dumpDatPrefixLut
        if (   (jpg_enmDump_t)m_cfg->enmDump    >= jpg_enmDump_t::INOUT
            || (jpg_enmDump_t)m_cfg->h_cEnmDump >= jpg_enmDump_t::INOUT
            || (jpg_enmDump_t)m_cfg->itfEnmDump >= jpg_enmDump_t::INOUT
        ) {
            for (int idxLaC = 0; idxLaC < JPG_NUMB_LAC; ++idxLaC) {
                dumpDatCoeQtzInv(idxLaC);
            }
            for (int enmCoe = 0; enmCoe < (int)jpg_enmCoe_t::NUMB; ++enmCoe) {
                for (int idxLaC = 0; idxLaC < JPG_NUMB_LAC; ++idxLaC) {
                    dumpSizPrefixLut(enmCoe,idxLaC);
                    dumpDatPrefixLut(enmCoe,idxLaC);
                }
            }
        }
    }

    // for the first mcu in each frame
    if (m_cfg->idxMbX == 0 && m_cfg->idxMbY == 0 && m_cfg->idxMbR == 0) {
        // initialize bit stream
        m_numFbsFrame = 0;
        m_numRbsFrame = 0;
        m_numBitFrame = 0;
        memset(m_datFbsFrame, 0, JPG_NUMB_CHN * JPG_SIZE_FRAME_MAX_Y * JPG_SIZE_FRAME_MAX_X * sizeof(jpg_pxl_t));
        memset(m_datRbsFrame, 0, JPG_NUMB_CHN * JPG_SIZE_FRAME_MAX_Y * JPG_SIZE_FRAME_MAX_X * sizeof(jpg_pxl_t));

        // initial prev data
        memset(m_datCoeDcPrev, 0, sizeof(m_datCoeDcPrev));
    }
}

// procPrevIniPractice
void JPG_H_C::procPrevIniPractice()
{
    // INPUT
    // JPG_H_C_SIZE_DHT_MAX: maximum size of DHT
    // m_cfg->numLaC       :       number of channel
    // jpg_m_numSymbolDht  :       number of DHT symbol
    // jpg_m_datSymbolDht  :        value of DHT symbol

    // OUTPUT
    // m_sizPrefixLut      :        size  of the prefix in the LUT for Huffman codec
    // m_datPrefixLut      :        value of the prefix in the LUT for Huffman codec
}


// procCore
void JPG_H_C::procCore()
{
    for (int idxChn = 0; idxChn < JPG_NUMB_CHN; ++idxChn) {
        int idxSubEndY = ((idxChn == 0) && ((jpg_enmFormat_t)m_cfg->enmFormat != jpg_enmFormat_t::YUV422)) ? 1 : 0;
        int idxSubEndX = idxChn == 0 ? 1 : 0;
        for (int idxSubY = 0; idxSubY <= idxSubEndY; ++idxSubY) {
            for (int idxSubX = 0; idxSubX <= idxSubEndX ; ++idxSubX) {
                // zig-zag reorder (start from top-left)
                {
                    int idxZigZag = 0;
                    for (int idx = 0; idx <= (JPG_SIZE_BLK - 1) * 2; ++idx) {
                        int idxX = 0;
                        int idxY = 0;
                        if (idx % 2) {
                            for (idxY = 0; idxY <= idx; ++idxY) {
                                idxX = idx - idxY;
                                if (idxX >= JPG_SIZE_BLK || idxY >= JPG_SIZE_BLK)
                                    continue;
                                int true_idxY = (idxSubY + m_cfg->idxMbR) * JPG_SIZE_BLK + idxY;
                                int true_idxX = idxSubX * JPG_SIZE_BLK + idxX;
                                (*m_datCoeBlkZigZag)[idxChn][idxZigZag] = (*m_datCoeMb)[idxChn][true_idxY][true_idxX];
                                idxZigZag++;
                            }
                        }
                        else {
                            for (idxX = 0; idxX <= idx; ++idxX) {
                                idxY = idx - idxX;
                                if (idxX >= JPG_SIZE_BLK || idxY >= JPG_SIZE_BLK)
                                    continue;
                                int true_idxY = (idxSubY + m_cfg->idxMbR) * JPG_SIZE_BLK + idxY;
                                int true_idxX = idxSubX * JPG_SIZE_BLK + idxX;
                                (*m_datCoeBlkZigZag)[idxChn][idxZigZag] = (*m_datCoeMb)[idxChn][true_idxY][true_idxX];
                                idxZigZag++;
                            }
                        }
                    }
                }

                // symbol generate
                int numRle;
                numRle = procCorePre(idxChn);

                // huffman encoding
                procCoreEnc(idxChn, numRle);
            }
        }
    }
}

// procCorePrePractice
int JPG_H_C::procCorePrePractice(int idxChn)
{
    int idxRle = 0;
    // INPUT
    // m_datCoeZigZag: value of the    coefficient data of the current  block in zig-zag order
    // m_datCoeDcPrev: value of the DC coefficient data of the previous block

    // OUTPUT
    // m_datSymBol: value of symbol   data of the current block
    // m_datRes   : value of residual data of the current block
    return idxRle;
}

// procCoreEnc
void JPG_H_C::procCoreEncPractice(int idxChn, int numRle)
{
    // INPUT
    // m_datSymBol   : value of symbol   data of the current block
    // m_datRes      : value of residual data of the current block
    // m_sizPrefixLut: size  of prefix   data in the LUT for Huffman codec
    // m_sizPrefixLut: value of prefix   data in the LUT for Huffman codec

    // OUTPUT
    // call addBody(datBit, numBit) in for loop;
}

// procPost
void JPG_H_C::procPost()
{
    // basic
    JPG_UNIT::procPost();

    // for the last mcu in each frame
    if (m_cfg->idxMbX == m_cfg->numMbX - 1 && m_cfg->idxMbY == m_cfg->numMbY - 1 && m_cfg->idxMbR == m_cfg->numMbR - 1) {
        // stuff
        if (m_numBitFrame % 8 > 0) {
            int lenStuff = 8 - m_numBitFrame % 8;
            int datStuff = (1 << lenStuff) - 1;
            addBody(datStuff, lenStuff);
        }
        m_numRbsFrame = m_numBitFrame >> 3 ;

        //!!! START OF FBS
        // add header
        addHeader();
        memcpy(m_datFbsFrame + m_numFbsFrame, m_datRbsFrame, m_numRbsFrame);
        m_numFbsFrame += m_numRbsFrame;

        // EOI
        setDat16(JPG_DATA_HDR_EOI);
        //!!! END OF FBS
    }
}
