#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef struct  __attribute__((packed)) riff_header{
   char ckID[4]; //RIFF magic byte
   u32 ckSize;//file size
}riff_header;

typedef struct  __attribute__((packed)) wave_header{
   char waveID[4]; //WAVE 
   char ckID[4]; //fmt format chunk
   u32 ckSize; //chunk size
   u16 wFormatTag; //Type of format (1 is PCM) - 2 byte integer
   u16 wChannels; //Number of Channels - 2 byte integer
   u32 dwSamplesPerSec; //Sample Rate - 32 bit integer ample Rate = Number of Samples per second, or Hertz.
   u32 dwAvgBytesPerSec; //BFS BUFFER SIZE Sample Rate * BitsPerSample * Channels) / 8
   u16 wBlockAlign; //aligment byte
}wave_header;

typedef struct  __attribute__((packed)) pcm_header{
   u16 wBitsPerSample;
}pcm_header;

typedef struct  __attribute__((packed)) wav_header{
   riff_header riff_head;
   wave_header wave_head;
   pcm_header pcm_head;
}wav_header;

#define WV_PARSE_CHAR(WVCHAR,CTX,INDEX,SIZE) \
   do{\
      for(u32 i=0;i<SIZE;i++){\
         WVCHAR[i]=CTX[INDEX];\
         INDEX++;\
      }\
   }while(0);\

#define WAVE_PARSE_CHAR(WVCHAR,CTX,INDEX)  WV_PARSE_CHAR(WVCHAR,CTX,INDEX,sizeof(WVCHAR)); 

#define WV_PARSE_NUM(WVNUM,CTX,INDEX,SIZE) \
   do{\
      WVNUM^=WVNUM;\
      for(u32 i=0;i<SIZE;i++){\
         WVNUM|=CTX[INDEX]<<(i*8);\
         INDEX++;\
      }\
   }while(0);\

#define WAVE_PARSE_NUM(WVNUM,CTX,INDEX)  WV_PARSE_NUM(WVNUM,CTX,INDEX,sizeof(WVNUM));

#define WAVE_PARSE_NUM_CTX_INDEX(WVNUM) WAVE_PARSE_NUM(WVNUM,ctx,ctx_index);

#define WV_LOG_CHAR(MSG,WVCHAR,SIZE) \
   do{\
      puts(MSG); \
      fwrite(WVCHAR,1,SIZE,stdout);\
      puts("\n");\
   }while(0);\

#define WAVE_LOG_CHAR(MSG,WVCHAR)  WV_LOG_CHAR(MSG,WVCHAR,sizeof(WVCHAR));

#define WV_LOG_NUM(MSG,NUM) printf(MSG,NUM);

int main(){
   const char* filename="simple.wav";
   FILE* fptr=fopen(filename,"rb");
   if(!fptr){
      fprintf(stderr,"can not open file %si error:%s\n",filename,strerror(errno));
      return -1;
   }
   int is_ok=fseek(fptr,0,SEEK_END);
   if(is_ok==-1){
      fprintf(stderr,"can not seek file error:%s\n",strerror(errno));
      return -1;
   }
   unsigned long filesize=ftell(fptr);
   if(filesize<0){
      fprintf(stderr,"can not get file  size error:%s\n",strerror(errno));
      return -1;
   }
   is_ok=fseek(fptr,0,SEEK_SET);
   if(is_ok==-1){
      fprintf(stderr,"can not seek file error:%s\n",strerror(errno));
      return -1;
   }
   unsigned char* ctx=calloc(sizeof(unsigned char),filesize);
   if(ctx==NULL){
      fprintf(stderr,"can not allocate memory for file ctx error:%s\n",strerror(errno));
      return -1;
   }
   size_t read_bytef=fread(ctx,1,filesize,fptr);
   unsigned long ctx_index=0;
   wav_header wh;

   //RIFF 4 byte 1-4
   WAVE_PARSE_CHAR(wh.riff_head.ckID,ctx,ctx_index) 

   WV_LOG_CHAR("Magic byte: ",wh.riff_head.ckID,sizeof(wh.riff_head.ckID));

   WAVE_PARSE_NUM(wh.riff_head.ckSize,ctx,ctx_index);
   WV_LOG_NUM("Size of the RIFF HEADER:%x\n",wh.riff_head.ckSize);
   //printf("Size of the RIFF HEADER:%x\n",wh.riff_head.ckSize);

   WAVE_PARSE_CHAR(wh.wave_head.waveID,ctx,ctx_index);
   WV_LOG_CHAR("File Type Header: ",wh.wave_head.waveID,sizeof(wh.wave_head.waveID));

   WAVE_PARSE_CHAR(wh.wave_head.ckID,ctx,ctx_index); 
   WV_LOG_CHAR("format Chunk: ",wh.wave_head.ckID,sizeof(wh.wave_head.ckID));   

   WAVE_PARSE_NUM(wh.wave_head.ckSize,ctx,ctx_index);
   WV_LOG_NUM("CHUNK size: %x\n",wh.wave_head.ckSize);
 
   WAVE_PARSE_NUM(wh.wave_head.wFormatTag,ctx,ctx_index);
   WV_LOG_NUM("Format: %x\n",wh.wave_head.wFormatTag);

   WAVE_PARSE_NUM(wh.wave_head.wChannels,ctx,ctx_index);
   WV_LOG_NUM("Channels: %d\n",wh.wave_head.wChannels);   

   WAVE_PARSE_NUM(wh.wave_head.dwSamplesPerSec,ctx,ctx_index);
   WV_LOG_NUM("Sample FRequency: %d\n",wh.wave_head.dwSamplesPerSec);   

   WAVE_PARSE_NUM(wh.wave_head.dwAvgBytesPerSec,ctx,ctx_index);
   WV_LOG_NUM("AVERGAE BYTE PER SEC: %d\n",wh.wave_head.dwAvgBytesPerSec);

   WAVE_PARSE_NUM(wh.wave_head.wBlockAlign,ctx,ctx_index);
   WV_LOG_NUM("Byte for alignment: %d\n",wh.wave_head.wBlockAlign);

   WAVE_PARSE_NUM(wh.pcm_head.wBitsPerSample,ctx,ctx_index);
   WV_LOG_NUM("Bit Per Sample: %d\n",wh.pcm_head.wBitsPerSample);   

   free(ctx);
   fclose(fptr);
}
