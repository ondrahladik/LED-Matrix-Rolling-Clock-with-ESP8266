bool RunText = false; // Do not start a ticker if another one is already running

void showDigit(char ch, int col, const uint8_t *data)
{
  if(dy<-8 | dy>8) return;
  int len = pgm_read_byte(data);
  int w = pgm_read_byte(data + 1 + ch * len);
  col += dx;
  for (int i = 0; i < w; i++)
    if(col+i>=0 && col+i<8*NUM_MAX) {
      byte v = pgm_read_byte(data + 1 + ch * len + 1 + i);
      if(!dy) scr[col + i] = v; else scr[col + i] |= dy>0 ? v>>dy : v<<-dy;
    }
}


void setCol(int col, byte v)
{
  if(dy<-8 | dy>8) return;
  col += dx;
  if(col>=0 && col<8*NUM_MAX)
    if(!dy) scr[col] = v; else scr[col] |= dy>0 ? v>>dy : v<<-dy;
}


int showChar(char ch, const uint8_t *data)
{
  int len = pgm_read_byte(data);
  int i,w = pgm_read_byte(data + 1 + ch * len);
  for (i = 0; i < w; i++)
    scr[NUM_MAX*8 + i] = pgm_read_byte(data + 1 + ch * len + 1 + i);
  scr[NUM_MAX*8 + i] = 0;
  return w;
}


void printCharWithShift(unsigned char c, int shiftDelay) {
  if (c < ' ' || c > '~'+32) return;
  c -= 32;
  int w = showChar(c, font);
  for (int i=0; i<w+1; i++) {
    yield();
    MyWaitLoop(shiftDelay);
    scrollLeft();
    refreshAll();
    HandleOTAandWebServer();
    yield();
  }
}


void printCharWithShift2(unsigned char c, int shiftDelay) {
  if (c < ' ' || c > '~'+32) return;
  c -= 32;
  int w = showChar(c, font);
  for (int i=0; i<w+1; i++) {
    yield();
    MyWaitLoop(shiftDelay);
    refreshAll();
    HandleOTAandWebServer();
    yield();
  }
}


void printCharWithShift3(unsigned char c, int shiftDelay) {
  c -= 32;
  int w = showChar(c, clockfont);
  for (int i=0; i<w; i++) {
    yield();
    MyWaitLoop(shiftDelay);
    scrollLeft();
    refreshAll();
    HandleOTAandWebServer();
    yield();
  }
}


void printStringWithShift(const char* s, int shiftDelay)
{  
if (!RunText) { 
RunText = true;   
  while (*s) {
    printCharWithShift(*s, shiftDelay);
    s++;
  }
RunText = false;
}  
}


void printStringWithShift3(const char* s, int shiftDelay){
if (!RunText) { 
RunText = true;  
  while (*s) {
    printCharWithShift3(*s, shiftDelay);
    s++;}
RunText = false;}}


String cleanText(String text) {
  text.replace("á", "a");
  text.replace("č", "c");
  text.replace("ď", "d");
  text.replace("é", "e");
  text.replace("ě", "e");
  text.replace("í", "i");
  text.replace("ň", "n");
  text.replace("ó", "o");
  text.replace("ř", "r");
  text.replace("š", "s");
  text.replace("ť", "t");
  text.replace("ú", "u");
  text.replace("ů", "u");
  text.replace("ý", "y");
  text.replace("ž", "z");
  text.replace("Á", "A");
  text.replace("Č", "C");
  text.replace("Ď", "D");
  text.replace("É", "E");
  text.replace("Ě", "E");
  text.replace("Í", "I");
  text.replace("Ň", "N");
  text.replace("Ó", "O");
  text.replace("Ř", "R");
  text.replace("Š", "S");
  text.replace("Ť", "T");
  text.replace("Ú", "U");
  text.replace("Ů", "U");
  text.replace("Ý", "Y");
  text.replace("Ž", "Z");
  text.replace("’", "'");
  text.replace("“", "\"");
  text.replace("”", "\"");
  text.replace("`", "'");
  text.replace("‘", "'");
  text.replace("„", "'");
  text.replace("\\\"", "'");
  text.replace("•", "-");
  text.replace("é", "e");
  text.replace("è", "e");
  text.replace("ë", "e");
  text.replace("ê", "e");
  text.replace("à", String(uae));
  text.replace("â", String(uae));
  text.replace("ù", String(uue));
  text.replace("ç", "c");
  text.replace("î", "i");
  text.replace("ï", "i");
  text.replace("ô", String(uoe));
  text.replace("…", "...");
  text.replace("–", "-");
  text.replace("Â", String(uAe));
  text.replace("À", String(uAe));
  text.replace("æ", String(uae));
  text.replace("Æ", String(uAe));
  text.replace("É", "E");
  text.replace("È", "E");
  text.replace("Ë", "E");
  text.replace("Ô", String(uOe));
  text.replace("Ö", String(uOe));
  text.replace("ö", String(uoe));
  text.replace("œ", String(uoe));
  text.replace("Œ", String(uOe));
  text.replace("Ù", String(uUe));
  text.replace("Û", String(uUe));
  text.replace("Ü", String(uUe));
  text.replace("ü", String(uue));
  text.replace("Ä", String(uAe));
  text.replace("ä", String(uae));
  text.replace("ß", String(uss));
  text.replace("»", "'");
  text.replace("«", "'");
  return text;}
