//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_unit_dump.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : unit related codes (dump)
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#include "jpg_unit.hpp"


//*** FUNCTION *****************************************************************
// dumpFile
void JPG_UNIT::dumpFile()
{
    // dumpDatOriMb
    if (   ((jpg_enmDump_t)m_cfg->dctEnmDump >= jpg_enmDump_t::INOUT && m_strTag == "JPG_DCT")
    ) {
        for (int idxChn = 0; idxChn < m_cfg->numChn; ++idxChn)
            dumpDatOriMb(idxChn);
    }

    // dumpDatCoeMb
    if (   ((jpg_enmDump_t)m_cfg->dctEnmDump >= jpg_enmDump_t::INOUT && m_strTag == "JPG_DCT")
    ) {
        for (int idxChn = 0; idxChn < m_cfg->numChn; ++idxChn)
            dumpDatCoeMb(idxChn);
    }
}

// dumpDatOriMb
void JPG_UNIT::dumpDatOriMb(
int idxChn)
{
    int    datShf    = idxChn == 0 ? 0 : JPG_DATA_SHIFT_CH;
    string strObj    = "datOriMb";
    string strIdx[3] = {"Y", "U", "V"};
    string strTyp    = "S0I8F0";
    string strPst    = "dat";
    int    datMsk    = 0xff;
    string strFmt    = "%02x";
    int    siz       = (m_cfg->sizMb >> datShf);
    int    idxDlt    = 1;
    JPG_FUNC_DUMP_D_2(m_dumpDatOriMbFlg[idxChn]
        ,             m_dumpDatOriMbFpt[idxChn]
        ,             strObj, strIdx[idxChn], strTyp, strPst
        ,             (*m_datOriMb)[idxChn]
        ,             datMsk, strFmt
        ,             siz, idxDlt
        ,             siz, idxDlt
    );
}

// dumpDatCoeMb
void JPG_UNIT::dumpDatCoeMb(
int idxChn)
{
    int    datShf    = idxChn == 0 ? 0 : JPG_DATA_SHIFT_CH;
    string strObj    = "datCoeMb";
    string strIdx[3] = {"Y", "U", "V"};
    string strTyp    = "S0I8F0";
    string strPst    = "dat";
    int    datMsk    = 0xff;
    string strFmt    = "%02x";
    int    siz       = (m_cfg->sizMb >> datShf);
    int    idxDlt    = 1;
    JPG_FUNC_DUMP_D_2(m_dumpDatCoeMbFlg[idxChn]
        ,             m_dumpDatCoeMbFpt[idxChn]
        ,             strObj, strIdx[idxChn], strTyp, strPst
        ,             (*m_datCoeMb)[idxChn]
        ,             datMsk, strFmt
        ,             siz, idxDlt
        ,             siz, idxDlt
    );
}
