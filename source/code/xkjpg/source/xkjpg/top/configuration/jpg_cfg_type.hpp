//------------------------------------------------------------------------------
    //
    //  Filename       : jpg_cfg_type.hpp
    //  Author         : Huang Leilei
    //  Status         : phase 000
    //  Created        : 2026-09-17
    //  Description    : configuration related header (type)
    //
//------------------------------------------------------------------------------
    //
    //  *** auto-generated, please do NOT modify it mannually ***
    //
//------------------------------------------------------------------------------

#ifndef __JPG_CFG_TYPE_HPP__
#define __JPG_CFG_TYPE_HPP__

//*** INCLUDE ******************************************************************
    #include "jpg_common.hpp"


//*** TYPE *********************************************************************
    struct jpg_cfg_t {
        // changeable
        int         idxFrame;
        int         idxMbX;
        int         idxMbY;
        int         idxMbR;
        int         trueSizMbX;
        int         trueSizMbY;
        int         idxBsCfg;

        // top
        string      strFileInp;
        string      strFileOut;
        string      strPrefixDump;
        string      strPrefixLoad;
        bool        flgDumpCsv;
        bool        flgDumpYuvRec;
        bool        flgDumpDbg;
        bool        flgDistortion[2];
        int         numFrame;
        int         numChn;
        int         idxFrameBgn;
        int         sizFrameX;
        int         sizFrameY;
        int         sizMb;
        int         enmModRun;
        int         enmFormat;
        int         enmProc;
        int         enmInfo;
        int         enmDump;

        // descreteCosineTransform
        bool        dctFlgProc;
        int         dctEnmLoad;
        int         dctEnmDump;

        // huffmanEncoding
        bool        h_cFlgProc;
        int         h_cEnmLoad;
        int         h_cEnmDump;

        // interface
        bool        itfFlgProc;
        int         itfEnmLoad;
        int         itfEnmDump;

        // derived
        int         numMbX;
        int         numMbY;
        int         numMbR;
        int         numLaC;
        int         trueSizFrameX;
        int         trueSizFrameY;

        // =
        jpg_cfg_t &operator=(const jpg_cfg_t &cfg) {
            // changeable
            idxFrame            = cfg.idxFrame     ;
            idxMbX              = cfg.idxMbX       ;
            idxMbY              = cfg.idxMbY       ;
            idxMbR              = cfg.idxMbR       ;
            trueSizMbX          = cfg.trueSizMbX   ;
            trueSizMbY          = cfg.trueSizMbY   ;
            idxBsCfg            = cfg.idxBsCfg     ;

            // top
            strFileInp          = cfg.strFileInp   ;
            strFileOut          = cfg.strFileOut   ;
            strPrefixDump       = cfg.strPrefixDump;
            strPrefixLoad       = cfg.strPrefixLoad;
            flgDumpCsv          = cfg.flgDumpCsv   ;
            flgDumpYuvRec       = cfg.flgDumpYuvRec;
            flgDumpDbg          = cfg.flgDumpDbg   ;
            memcpy(flgDistortion, cfg.flgDistortion, sizeof(flgDistortion));
            numFrame            = cfg.numFrame     ;
            numChn              = cfg.numChn       ;
            idxFrameBgn         = cfg.idxFrameBgn  ;
            sizFrameX           = cfg.sizFrameX    ;
            sizFrameY           = cfg.sizFrameY    ;
            sizMb               = cfg.sizMb        ;
            enmModRun           = cfg.enmModRun    ;
            enmFormat           = cfg.enmFormat    ;
            enmProc             = cfg.enmProc      ;
            enmInfo             = cfg.enmInfo      ;
            enmDump             = cfg.enmDump      ;

            // descreteCosineTransform
            dctFlgProc          = cfg.dctFlgProc   ;
            dctEnmLoad          = cfg.dctEnmLoad   ;
            dctEnmDump          = cfg.dctEnmDump   ;

            // huffmanEncoding
            h_cFlgProc          = cfg.h_cFlgProc   ;
            h_cEnmLoad          = cfg.h_cEnmLoad   ;
            h_cEnmDump          = cfg.h_cEnmDump   ;

            // interface
            itfFlgProc          = cfg.itfFlgProc   ;
            itfEnmLoad          = cfg.itfEnmLoad   ;
            itfEnmDump          = cfg.itfEnmDump   ;

            // derived
            numMbX              = cfg.numMbX       ;
            numMbY              = cfg.numMbY       ;
            numMbR              = cfg.numMbR       ;
            numLaC              = cfg.numLaC       ;
            trueSizFrameX       = cfg.trueSizFrameX;
            trueSizFrameY       = cfg.trueSizFrameY;
            return *this;
        }
    };

#endif /* __JPG_CFG_TYPE_HPP__ */
