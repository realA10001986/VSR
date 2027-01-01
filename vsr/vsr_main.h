/*
 * -------------------------------------------------------------------
 * Voltage Systems Regulator
 * (C) 2024-2027 Thomas Winischhofer (A10001986)
 * https://github.com/realA10001986/VSR
 * https://vsr.out-a-ti.me
 * This code was written without the use of artificial intelligence.
 *
 * Main
 *
 * -------------------------------------------------------------------
 * License: Modified MIT NON-AI
 * 
 * Permission is hereby granted, free of charge, to any person or entity
 * obtaining copy of this software and associated documentation files 
 * (the "Software"), to deal in the Software without restriction, including 
 * without limitation the rights to use, copy, modify, merge, publish, 
 * distribute, sublicense, and/or sell copies of the Software, and to 
 * permit persons to whom the Software is furnished to do so, subject to 
 * the following conditions:
 *
 * 1. The above copyright notice and this permission notice in its entirety 
 *    shall be included in all copies or substantial portions of the Software.
 *
 * 2. Links inside the Software pointing to the original source must not be
 *    changed or removed.
 *
 * 3. The Software and any modifications made to it may not be used for the
 *    purpose of training or improving machine learning algorithms, including
 *    but not limited to artificial intelligence, natural language processing, 
 *    or data mining. This condition applies to any derivatives, modifications, 
 *    or updates based on the Software code. Any usage of the Software in an 
 *    AI-training dataset is considered a breach of this License.
 *
 * 4. The Software may not be included in any dataset used for training or
 *    improving machine learning algorithms, including but not limited to 
 *    artificial intelligence, natural language processing, or data mining.
 *
 * 5. Any person or organization found to be in violation of these restrictions
 *    will be subject to legal action and may be held liable for any damages
 *    resulting from such use.
 * 
 * 6. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 *    OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF 
 *    MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. 
 *    IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY 
 *    CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, 
 *    TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE 
 *    SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#ifndef _VSR_MAIN_H
#define _VSR_MAIN_H

// Durations of tt phases for *internal* tt
#define P0_DUR          1000    // acceleration phase (stand-alone; only relay-click-lead). Must be >= 600
#define P1_DUR_TCD      6600    // time tunnel phase (synced; overruled by TCD network commands)
#define P1_DUR          5000    // time tunnel phase (stand-alone)
#define P2_DUR          3000    // re-entry phase

void main_boot();
void main_boot2();
void main_setup();
void main_loop();

void flushDelayedSave();

void play_volchg();
void volWasChanged(bool actualVol = true);
void increaseVolume();
void decreaseVolume();

void timeTravel(bool TCDtriggered, uint16_t P0Dur = P0_DUR, uint16_t P1Dur = 0);
void global_timetravel();

void displaySysMsg(const char *msg, unsigned long timeout);

void cmChanged();

void ssEnd();
void ssRestartTimer();

void showWaitSequence(bool force = false);
void endWaitSequence();
void doUploadSpinner(int doStart, int progress);
void showCopyError();
void showNumber(int num);

void ButLEDsOff();
void allOff();
void prepareReboot();

void display_ip();

void myCustomDelay_KP(unsigned long mydel);
void mydelay(unsigned long mydel);
unsigned long millisNonZero();

bool addCmdQueue(uint32_t command);
void bttfn_loop();

// LED display modes
extern int userDispMode;
#define    NUM_UDM 3  // number of user-selectable display modes
enum {
   LDM_WHEELS = 0,    // display pushwheel values
   LDM_TCDS,          // display TCD speed (GPS, RE, Futaba, ...)
   LDM_TEMP,          // display temperature
   LDM_BM,            // display button mode  (not for userDispMode)
   LDM_SYS            // display system message (with time-out) (not for userDispMode)
};

extern unsigned long udispchgnow;
extern unsigned long butchgnow;

extern unsigned long powerupMillis;

extern vsrDisplay vsrdisplay;
extern vsrBLEDs vsrLEDs;

extern bool showUpdAvail;

extern bool signalBM;

extern bool haveTCDTemp;
extern bool haveTempSens;

extern bool showBM;

extern bool TCDbyWire;

extern bool FPBUnitIsOn;
extern bool vsrNM;

extern bool TTrunning;
extern bool TTrunningIOonly;

extern bool bttfnTT;
extern bool ignTT;

extern bool networkTimeTravel;
extern bool networkReentry;
extern bool networkAbort;
extern bool networkAlarm;
extern uint16_t networkLead;
extern uint16_t networkP1;

extern bool doPrepareTT;
extern bool doWakeup;

extern int  vsrBusy;
extern int  blockScan;

extern bool ssActive;

extern int     bttfnHaveTCDSSID;
extern char    TCDSSID[];
extern uint8_t TCDpwMarker;

#endif
