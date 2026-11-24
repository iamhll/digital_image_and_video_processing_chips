//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_h_c_load.cpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : huffman_encoding related codes (load)
    //
//------------------------------------------------------------------------------

//*** INCLUDE ******************************************************************
#include "jpg_h_c.hpp"


//*** FUNCTION *****************************************************************
// loadPipe
void JPG_H_C::loadPipe()
{
    // basic
    // !!! loadPipe of JPG_UNIT is disabled
    //JPG_UNIT::loadPipe();

    // information (dct)
    m_dct->cpyCoeMcu(*m_datCoeMcu);
}
