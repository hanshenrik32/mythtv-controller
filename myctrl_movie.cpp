//
// Show movie overview
//
#include <stdlib.h>
#include <stdio.h>
#include <mysql.h>                      // mysql stuf
#include <dirent.h>                     // dir functions
#include <linux/limits.h>
#include <sys/stat.h>                   // stats func for file/dir info struct
#include <string>
#include <ctime>
#define _UNICODE
#include <iostream>
#include <MediaInfo/MediaInfo.h>
#include <sstream>
#include <fmt/format.h>


#include "renderer.h"
#include "utility.h"
#include "myctrl_movie.h"
#include "readjpg.h"
#include "myth_vlcplayer.h"
#include "myctrl_music.h"
#include "myth_config.h"


extern Renderer renderer;
extern Renderer movieRenderer;

extern MFont myfont;
extern MFont myfont2;


//extern mFont font12;  // 12px font
//extern mFont font18;  // 18px font
// extern mFont font24;  // 24px font

extern config_icons config_menu;

using namespace std;
using namespace MediaInfoLib;

extern FILE *logfile;
extern char debuglogdata[1024];                                // used by log system

extern float configdefaultmoviefontsize;                       // font size
extern char configmoviepath[256];                              //
extern char configdefaultmoviepath[256];
extern char configbackend[];
extern const char *dbname;
extern char configmysqluser[256];                              // /mythtv/mysql access info
extern char configmysqlpass[256];                              //
extern char configmysqlhost[256];                              //
extern char configdefaultplayer[];                           // default movie player
extern int configmythtvver;
extern int configxbmcver;
extern int screen_size;
extern unsigned int filmoversigt_antal;
extern int film_key_selected;
extern int film_select_iconnr;
extern GLuint _defaultdvdcover;
extern GLuint _defaultdvdcover_mask;
extern GLuint _defaultdvdcover2;
extern bool global_use_internal_music_loader_system;
const float textcolor_movie_oversigt[3]={0.8f,0.8f,0.8f};
extern GLint cur_avail_mem_kb;
extern unsigned int filmoversigt_antal;
extern bool vis_uv_meter;                                 // uv meter er igang med at blive vist
extern int movie_oversigt_loaded_nr;
extern bool movie_oversigt_gfx_loading;
extern char keybuffer[];                                    // keyboard buffer

// window info
extern int orgwinsizey;
extern int orgwinsizex;

extern GLuint _textureId9_askbox;

// extern Character characters[];

extern GLuint big_search_bar; // need change name to more generic name when used in movie search overview

// ****************************************************************************************
//
// constructor
//
// ****************************************************************************************

film_oversigt_type::film_oversigt_type() {
  film_id=0;				// filmid i mysql
  film_title=new char[128];
  film_subtitle=new char[1024];	      // film info (sub title)
  film_filename=new char[256];	      // path to file to play
  film_coverfile=new char[256];	      // path to created (by convert) 3d gfx file
  film_adddate=new char[25];		      // format (åååå-mm-dd hh:mm:ss)
  rating=new char[100];		            // imdb rating
  format=new char[100];		            // movie format
  textureId=0;		                  	// texture id for 3D cover hvis der findes en cover til filmen
  frontcover=0;			                  // normal cover
  length=0;	                    			// film length
  year=0;				                      // aar som den udkom
  userrating=0;			                  // bruger rating
  insertdatetime=0;			              // date added to db
  film_imdbnr=new char[20];           //
  category_name=new char[128];	      // from mythtv film type (tal = database)
  genre=new char[200];		            //
  if (genre) strcpy(genre,"");
  if (format) strcpy(format,"");
  for(int n=0;n<20;n++) strcpy(cast[n],"");
  cover3d=false;
}

// ****************************************************************************************
// destructor
// ****************************************************************************************

film_oversigt_type::~film_oversigt_type() {
/*
  delete [] film_title;
  delete [] film_subtitle;
  delete [] film_filename;
  delete [] film_coverfile;
  delete [] film_adddate;
  delete [] rating;
  delete [] film_imdbnr;
  delete [] category_name;
  delete [] genre;
  delete [] format;
*/
}



// ****************************************************************************************
//
// gem texture filname
//
// ****************************************************************************************

void film_oversigt_type::settextureidfile(char *filename) {
  if (textureId==0) textureId=loadTexture ((char *) filename);
}


// ****************************************************************************************
//
// ****************************************************************************************

void film_oversigt_type::swap_film(film_oversigt_type *film1,film_oversigt_type *film2) {
  film_oversigt_type tempfilm;
  int i;
  if ((film1) && (film2)) {
    // gem org
    tempfilm.textureId = film1->textureId;
    tempfilm.film_id   = film1->film_id;
    tempfilm.length    = film1->length;
    tempfilm.year      = film1->year;
    tempfilm.userrating= film1->userrating;
    strcpy(tempfilm.rating , film1->rating);
    strcpy(tempfilm.film_imdbnr , film1->film_imdbnr);
    strcpy(tempfilm.film_title , film1->film_title);
    strcpy(tempfilm.film_coverfile , film1->film_coverfile);
    strcpy(tempfilm.film_filename , film1->film_filename);
    strcpy(tempfilm.film_adddate , film1->film_adddate);
    tempfilm.cover3d   =film1->cover3d;
    strcpy(tempfilm.film_subtitle , film1->film_subtitle);
    strcpy(tempfilm.category_name, film1->category_name);
    strcpy(tempfilm.genre , film1->genre);
    strcpy(tempfilm.format , film1->format);
    for(i=0;i<castlinieantal;i++) {
      strcpy(tempfilm.cast[i],film1->cast[i]);
    }
    // copy 2 to 1
    film1->textureId=film2->textureId;
    film1->film_id=film2->film_id;
    film1->length=film2->length;
    film1->year=film2->year;
    film1->userrating=film2->userrating;
    strcpy(film1->rating,film2->rating);
    strcpy(film1->film_imdbnr,film2->film_imdbnr);
    strcpy(film1->film_title,film2->film_title);
    strcpy(film1->film_coverfile,film2->film_coverfile);
    strcpy(film1->film_filename,film2->film_filename);
    strcpy(film1->film_adddate,film2->film_adddate);
    film1->cover3d=film2->cover3d;
    strcpy(film1->film_subtitle,film2->film_subtitle);
    strcpy(film1->category_name,film2->category_name);
    strcpy(film1->genre,film2->genre);
    strcpy(film1->format,film2->format);
    for(i=0;i<castlinieantal;i++) {
      strcpy(film1->cast[i],film2->cast[i]);
    }
    // copy 1(gemt) til 2
    film2->textureId=tempfilm.textureId;
    film2->film_id=tempfilm.film_id;
    film2->length=tempfilm.length;
    film2->year=tempfilm.year;
    film2->userrating=tempfilm.userrating;
    strcpy(film2->rating,tempfilm.rating);
    strcpy(film2->film_imdbnr,tempfilm.film_imdbnr);
    strcpy(film2->film_title,tempfilm.film_title);
    strcpy(film2->film_coverfile,tempfilm.film_coverfile);
    strcpy(film2->film_filename,tempfilm.film_filename);
    strcpy(film2->film_adddate,tempfilm.film_adddate);
    film2->cover3d=tempfilm.cover3d;
    strcpy(film2->film_subtitle,tempfilm.film_subtitle);
    strcpy(film2->category_name,tempfilm.category_name);
    strcpy(film2->genre,tempfilm.genre);
    strcpy(film2->format,tempfilm.format);
    for(i=0;i<castlinieantal;i++) {
      strcpy(film2->cast[i],tempfilm.cast[i]);
    }
  }
}



// ****************************************************************************************
// reset film info
//
// ****************************************************************************************

void film_oversigt_type::resetfilm() {
  // reset film oversigt
  strcpy(film_coverfile,"");
  strcpy(category_name,"");
  strcpy(format,"");
  strcpy(genre,"");
  strcpy(rating,"");
  strcpy(film_imdbnr,"");
  strcpy(film_title,"");
  strcpy(film_filename,"");
  strcpy(film_adddate,"");
  strcpy(film_subtitle,"");
  for(int n=0;n<castlinieantal;n++) strcpy(cast[n],"");
  length=0;	                    			// film length
  year=0;				                      // aar som den udkom
  userrating=0;			                  // bruger rating
  Bitrate=0;
  Frate=0;
  Width=0;
  High=0;
  Flesize=0;
  cover3d=false;
  film_id=0;
  insertdatetime=0;			              // date added to db
  textureId=0;                    // texture id for 3D cover hvis der findes en cover til filmen
}


// ****************************************************************************************
//
// get media info and update movie info
//
// ****************************************************************************************

bool film_oversigt_type::get_media_info_from_file(char *moviepath) {
  MediaInfo MI;
  unsigned long ll;
  string movfile;
  movfile=moviepath;
  std::wstring wstr=std::wstring(movfile.begin(),movfile.end());
  std::wstring path(wstr);
  if ((MI.Open(path)) && (movfile.substr(movfile.find_last_of(".") + 1) != "iso")) {
    std::wstring codec = MI.Get(Stream_General, 0, L"Format");
    std::wstring Duration = MI.Get(Stream_General, 0, L"Duration");             // in ms Duration
    std::wstring Title = MI.Get(Stream_General, 0, L"Title");                   // in ms Duration
    std::wstring Bitrate = MI.Get(Stream_General, 0, L"BitRate");               // in bitrate
    std::wstring Framerate = MI.Get(Stream_General, 0, L"FrameRate");           // in bitrate
    std::wstring Lenght = MI.Get(Stream_General, 0, L"Length");                 // in bitrate
    std::wstring Width = MI.Get(Stream_Video, 0, L"Width");
    std::wstring High = MI.Get(Stream_Video, 0, L"Height");
    std::wstring Format = MI.Get(Stream_General, 0, L"Format");   
    std::wstring Filsize = MI.Get(Stream_General, 0, L"FileSize");
    if (Framerate.size()>0) setFramerate(stoul(Framerate));
    if (Duration.size()>0) setfilmlength((stoul(Duration))*0.001/60);  // calc to min
    if (Bitrate.size()>0) setBitrate(stoul(Bitrate));
    if (Width.size()>0) setWidth(stoul(Width));
    if (High.size()>0) setHigh(stoul(High));
    string s( Format.begin(), Format.end());
    if (Format.size()>0) setFormat((char *) s.c_str());
    string fs(  Filsize.begin(),  Filsize.end());
    if (Filsize.size()>0) Flesize=atol(fs.c_str());
    MI.Close();
    return(1);
  } else return(0);
}



// ****************************************************************************************
//
// constructor
//
// ****************************************************************************************

film_oversigt_typem::film_oversigt_typem(unsigned int antal) {
  // filmoversigt=new film_oversigt_type[antal];
  filmoversigt.clear();
  filmoversigtsize=antal;
  film_oversigt_loaded=false;
  film_is_playing=false;
  film_is_pause=false;
  volume=100;
}


// ****************************************************************************************
//
// destructor
//
// ****************************************************************************************

film_oversigt_typem::~film_oversigt_typem() {
  // if (filmoversigt) delete [] filmoversigt;
  filmoversigtsize=0;
}


// ****************************************************************************************
//
// reset all movies in array
//
// ****************************************************************************************

void film_oversigt_typem::resetallefilm() {
    for(unsigned int i=0;i<filmoversigtsize-1;i++) {
      filmoversigt[i].resetfilm();			// back cover
  }
}


// back 10 sec playing movie

void film_oversigt_typem::tilbage10sec() {
  vlc_controller::tilbage10sec();
}

void film_oversigt_typem::tilbage60sec() {
  vlc_controller::tilbage60sec();
}


// ff 10 sec playing movie

void film_oversigt_typem::frem10sec() {
  vlc_controller::frem10sec();
}

void film_oversigt_typem::frem60sec() {
  vlc_controller::frem60sec();
}

// ****************************************************************************************
//
// get movie length in ms
//
// ****************************************************************************************


long film_oversigt_typem::get_movie_length_ms() {
  return(vlc_controller::get_length_in_ms());
}

// ****************************************************************************************
//  
// get movie position
//
// ****************************************************************************************

long film_oversigt_typem::get_movie_pos() {
  return(vlc_controller::get_position());
}



// ****************************************************************************************
//
// default player
// stop playing movie
//
// ****************************************************************************************

void film_oversigt_typem::stopmovie() {
  std::string systemplayer;
  if (vlc_in_playing()) {
    vlc_controller::stopmedia();
    film_is_playing=false;
  }
  if (film_is_playing) {
    //write to debug log
    if (strcmp("internal",configdefaultplayer)!=0) {
      systemplayer=configdefaultplayer;
      if (systemplayer=="/usr/bin/mpv") do_system_call("killall -9 mpv");
      else if (systemplayer=="/snap/bin/vlc") do_system_call("killall -9 vlc");
      else if (systemplayer=="/usr/bin/mplayer") do_system_call("killall -9 mplayer");
    }
    write_logfile(logfile,(char *) "Stop playing movie.");
  }
  film_is_playing=false;
}



// ****************************************************************************************
//
// After start play get subtitle info (called from main after movie start)
//
// ****************************************************************************************

bool film_oversigt_typem::GetSubtitleTracks() {
  // show subtitle tracks
  vlc_controller::GetSubtitleTracks();
  return(true);
}


// ****************************************************************************************
//
// Return antal sub tracks
//
// ****************************************************************************************


int film_oversigt_typem::antal_sub_tracks() {
  int antal=vlc_controller::antal_sub_tracks();
  return(antal);
}


// ****************************************************************************************
//
// Return active audio track name
//
// ****************************************************************************************

std::string film_oversigt_typem::active_audiotrack_name() {
  return(vlc_controller::active_audiotrack_name());
}

// ****************************************************************************************
//
// Return active audio track id
//
// ****************************************************************************************

int film_oversigt_typem::active_audiotrack_id() {
  return(vlc_controller::active_audiotrack_id());
}

// ****************************************************************************************
//
// Return antal audio tracks
//
// ****************************************************************************************

int film_oversigt_typem::antal_audio_tracks() {
  int antal=vlc_controller::antal_audio_tracks();
  return(antal);
}


// ****************************************************************************************
//
// select subtitle active by name
//
// ****************************************************************************************

bool film_oversigt_typem::SelectSubtitle(const std::string& search) {
  vlc_controller::SelectSubtitle(search);
  return(true);
}



// ****************************************************************************************
//
// Get antal lydspor
//
// ****************************************************************************************


int film_oversigt_typem::GetAudioTracks() {
  int ok=vlc_controller::GetAudioTracks();
  return(1);
}


// ****************************************************************************************
//
// Return true if movie is playing (by vlc)
//
// ****************************************************************************************


bool film_oversigt_typem::libvlc_player_play() {
 if (vlc_mp != nullptr && libvlc_media_player_is_playing(vlc_mp)) {
    return(1);
  }  
  return(0);
}


// ****************************************************************************************
//
// Play streams from path and update db abount nr of play
//
// ****************************************************************************************

int film_oversigt_typem::playmovie(int nr) {
  int err=0;
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  std::string updatedbplayed;
  std::string systemcmd;
  std::string useconfigdefaultplayer;
  char *database = (char *) "mythtvcontroller";
  conn=mysql_init(NULL);
  useconfigdefaultplayer=configdefaultplayer;
  if (conn) {
    if (!(mysql_real_connect(conn, configmysqlhost, configmysqluser, configmysqlpass, database, 0, NULL, 0))) {
      fprintf(stderr, "MySQL connection failed: %s\n", mysql_error(conn));
      mysql_close(conn);
      return 0;
    }
    updatedbplayed = fmt::format("update videometadata set playcount=playcount+1 where filename like '%{}%'", this->filmoversigt[nr].getfilmfilename());
    if (mysql_query(conn, updatedbplayed.c_str()) != 0) {
      fprintf(stderr, "MySQL query failed: %s\n", mysql_error(conn));
      mysql_close(conn);
      return 0;
    }
    res = mysql_store_result(conn);
    mysql_close(conn);
  }
  sprintf(debuglogdata,"Start play use player %s",configdefaultplayer);
  write_logfile(logfile,(char *) debuglogdata);  
  if (film_is_playing) {
    write_logfile(logfile,(char *) "Stop playing last movie before start new");
    // stop playing (active movie) before start new
    if (vlc_in_playing()) vlc_controller::stopmedia();
  }
  film_is_playing=true;                                       // set playing flag
  if (strncmp(configdefaultplayer,"Internal",8)==0) {
    vlc_controller::playmedia(this->filmoversigt[nr].getfilmfilename());
    getsubs_timer=1;
  } else {
    if (useconfigdefaultplayer=="/usr/bin/mpv") useconfigdefaultplayer=useconfigdefaultplayer + " --fs";
    else if (useconfigdefaultplayer=="/snap/bin/vlc") useconfigdefaultplayer=useconfigdefaultplayer + " --fullscreen";
    else if (useconfigdefaultplayer=="/usr/bin/mplayer") useconfigdefaultplayer=useconfigdefaultplayer + " -fs";
    systemcmd = fmt::format("{} '{}' &",useconfigdefaultplayer,this->filmoversigt[nr].getfilmfilename());
    if (do_system_call(systemcmd)==false) err=-1; else err=0;
  }
  if ((err==-1) || (err==127)) {
    sprintf(debuglogdata,"Error start default player cmd: %s ",systemcmd.c_str());
    write_logfile(logfile,(char *) debuglogdata);
    film_is_playing=false;
    return(0);
  }
  return(1);
}

// *******************************************************************
//
// call to vlc class
//
// *******************************************************************

void film_oversigt_typem::vlc_initOpenGL() {
  initOpenGL();
}

// *******************************************************************
//
// call to vlc class
//
// *******************************************************************


void film_oversigt_typem::vlsupdateTexture() {
  updateTexture();
}


// *******************************************************************
//
// show video frams (playback texture)
//
// *******************************************************************

void film_oversigt_typem::show_vlc_frame(bool moviewindow) {
  if (moviewindow) {
    // std::cout << "new movie window" << endl;
    movieRenderer.AddVideoTextureRect( 0, getVideoTexture(), 0, 0,1920, 1080, 1,1,1,1);
  } else {
    // std::cout << "normal movie window" << endl;
    renderer.AddVideoTextureRect( 0, getVideoTexture(), 0, 0,1920, 1080, 1,1,1,1);
  }
}


// ****************************************************************************************
//
// pause movie
//
// ****************************************************************************************

void film_oversigt_typem::pausemovie() {
  vlc_controller::pause(1);
}

// ****************************************************************************************
//
// get position
//
// ****************************************************************************************

float film_oversigt_typem::getmovieposition() {
  return(vlc_controller::get_position());
}


// ****************************************************************************************
//
// ****************************************************************************************


void film_oversigt_typem::next_movie_chapther() {
  vlc_controller::pnext_chapter();
}


// ****************************************************************************************
//
// ****************************************************************************************

void film_oversigt_typem::prevous_movie_chapther() {
  vlc_controller::plast_chapter();
}


// ****************************************************************************************
//
// ****************************************************************************************

void film_oversigt_typem::volumeup() {
  if (volume<100) volume+=10;
  vlc_controller::volume_up(volume);
}


// ****************************************************************************************
//
// ****************************************************************************************

void film_oversigt_typem::volumedown() {
  if (volume>0) volume-=10;
  vlc_controller::volume_down(volume);
}


// ****************************************************************************************
//
// ****************************************************************************************

void film_oversigt_typem::setcolume(int volume) {
  //if ((volume>=0) && (volume<=100)) this->volume=volume;
  vlc_controller::setvolume(volume);
}


// sort movies after type

//type=0 by movie name
//type=1 by id
//type=2 by add date
//default by movie name

// ****************************************************************************************
//
// sort movies in array
//
// ****************************************************************************************

void film_oversigt_typem::sortfilm(int type) {
  bool swap=false;
  unsigned int i;
  unsigned int antal=get_film_antal();
  switch (type) {
    case 0:
      do {
        swap=false;
        for(i=0;i<antal-1;i++) {
          if (strcmp(filmoversigt[i].getfilmtitle(),filmoversigt[i+1].getfilmtitle())>0) {
            //filmoversigt->swap_film(&filmoversigt[i],&filmoversigt[i+1]);
            swap=true;
          }
        }
      } while(swap);
      break;
    case 1:
      do {
        swap=false;
        for(i=0;i<antal-1;i++) {
          if (filmoversigt[i].getfilmnr()>filmoversigt[i+1].getfilmnr()) {
            // filmoversigt->swap_film(&filmoversigt[i],&filmoversigt[i+1]);
            swap=true;
          }
        }
      } while(swap);
      break;
    case 2:
      do {
          swap=false;
          for(i=0;i<antal-1;i++) {
            if (strcmp(filmoversigt[i].getfilm_adddate(),filmoversigt[i+1].getfilm_adddate())>0) {
              // filmoversigt->swap_film(&filmoversigt[i],&filmoversigt[i+1]);
              swap=true;
            }
          }
      } while(swap);
      break;
    default:
      do {
        swap=false;
        for(i=0;i<antal-1;i++) {
          if (strcmp(filmoversigt[i].getfilmtitle(),filmoversigt[i+1].getfilmtitle())>0) {
            // filmoversigt->swap_film(&filmoversigt[i],&filmoversigt[i+1]);
            swap=true;
          }
        }
      } while(swap);
    }
}



// ****************************************************************************************
//
// load dvd gfx files covers in
//
// ****************************************************************************************


int film_oversigt_typem::load_film_dvcovers() {
    unsigned int i=0;					// hent alle 3d film covers
    char tmpfilename[200];
    while (i<filmoversigt.size()) {
      strcpy(tmpfilename,this->filmoversigt[i].getfilmcoverfile());
      if ((file_exists(tmpfilename)) && (this->filmoversigt[i].gettextureid()==0)) {
        this->filmoversigt[i].settextureidfile(tmpfilename);
      }
      i++;
    }
    return(1);
}


// ****************************************************************************************
//
// hent genre fra db
//
// ****************************************************************************************

void hentgenre(struct film_oversigt_type *film,unsigned int refnr) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  std::string sqlselect;
  unsigned int i;
  // mysql stuf
  sqlselect = fmt::format("select category,videogenre.genre from videometadata LEFT JOIN videogenre on videometadata.category=videogenre.intid where videometadata.intid={}",refnr);
  char *database = (char *) "mythconverg";
  conn=mysql_init(NULL);
  // Connect to database
  mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
  mysql_query(conn,"set NAMES 'utf8'");
  res = mysql_store_result(conn);
  mysql_query(conn,sqlselect.c_str());
  res = mysql_store_result(conn);
  i=0;
  if (res) {
    while ((res) && (((row = mysql_fetch_row(res)) != NULL) && (i<FILM_OVERSIGT_TYPE_SIZE))) {
      if (strlen(film->genre)<160) {
        if (i>0) strcat(film->genre,",");
        strcat(film->genre,row[1]);
        i++;
      }
    }
    mysql_close(conn);
  }
}


// ****************************************************************************************
//
// ****************************************************************************************

void hentcast(struct film_oversigt_type *film, unsigned int refnr) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  std::string sqlselect;
  int i=0;
  // mysql stuf
  // sprintf(sqlselect,"select videocast.cast from videometadatacast left join videocast on videometadatacast.idcast=videocast.intid where idvideo=%d",refnr);
  sqlselect = fmt::format("select videocast.cast from videometadatacast left join videocast on videometadatacast.idcast=videocast.intid where idvideo={}",refnr);
  // mysql stuf
  char *database = (char *) "mythconverg";
  conn=mysql_init(NULL);
  // Connect to database
  mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
  mysql_query(conn,"set NAMES 'utf8'");
  res = mysql_store_result(conn);
  mysql_query(conn,sqlselect.c_str());
  res = mysql_store_result(conn);
  if (res) {
    while ((res) && (((row = mysql_fetch_row(res)) != NULL) && (i<19))) {
      strcpy(film->cast[i],row[0]);		// hent crew
      i++;
    }
    mysql_close(conn);
  }
}



// ****************************************************************************************
//
// select conver file in movie edit mode
//
// ****************************************************************************************


std::string film_oversigt_typem::select_file_name(std::string startpath) {
  char filenamepath[1024];
  strcpy(filenamepath,"");
  std::string filenamepath1;
  std::string filename="";
  std::string popenstring="/usr/bin/zenity --file-selection --file-filter=*.*  --filename='";
  popenstring=popenstring + startpath + "' --modal --title=\"Select cover file.\" 2> /dev/null"; 
  FILE *f = popen(popenstring.c_str(), "r");
  fgets(filenamepath, 1024, f);
  if (!(f)) {
    return "";
  }
  fclose(f);
  if (strlen(filenamepath)>0) {
    filename = filenamepath;
  }
  return(filename);
}


// ****************************************************************************************
//
// select movieplayer
//
// ****************************************************************************************


std::string film_oversigt_typem::select_player() {
  char filenamepath[1024];
  strcpy(filenamepath,"");
  std::string filename="";
  std::string popenstring="/usr/bin/zenity --list --title=\"Vælg player\" --radiolist --column=\"Vælg\" --column=\"Type\" \
  TRUE \"Internal\" \
  FALSE \"mpv\" \
  FALSE \"mplayer\"";
  FILE *f = popen(popenstring.c_str(), "r");
  fgets(filenamepath, 1024, f);
  if (!(f)) {
    return "";
  }
  fclose(f);
  if (strlen(filenamepath)>0) {
    filename = filenamepath;
  }
  return(filename);
}


// ****************************************************************************************
//
// select movieplayer
//
// ****************************************************************************************


std::string film_oversigt_typem::select_player_resolution() {
  char filenamepath[1024];
  strcpy(filenamepath,"");
  std::string filename="";
  std::string popenstring="/usr/bin/zenity --list --title=\"Vælg player\" --radiolist --column=\"Vælg\" --column=\"Type\" \
  FALSE \"720p\" \
  TRUE \"1080p\" \
  FALSE \"4K\"";
  FILE *f = popen(popenstring.c_str(), "r");
  fgets(filenamepath, 1024, f);
  if (!(f)) {
    return "";
  }
  fclose(f);
  if (strlen(filenamepath)>0) {
    filename = filenamepath;
  }
  return(filename);
}


// ****************************************************************************************
//
// select movieplayer
//
// ****************************************************************************************


std::string film_oversigt_typem::select_enable_dual_screen_player() {
  char filenamepath[1024];
  strcpy(filenamepath,"");
  std::string filename="";
  std::string popenstring="/usr/bin/zenity --list --title=\"Vælg player mode\" --radiolist --column=\"Vælg\" --column=\"Type\" \
  TRUE \"Single Screen\" \
  FALSE \"Dual Screen\"";
  FILE *f = popen(popenstring.c_str(), "r");
  fgets(filenamepath, 1024, f);
  if (!(f)) {
    return "";
  }
  fclose(f);
  if (strlen(filenamepath)>0) {
    filename = filenamepath;
  }
  return(filename);
}


// ****************************************************************************************
//
// select uv mode
//
// ****************************************************************************************

std::string film_oversigt_typem::select_uv_screen_mode() {
  char filenamepath[1024];
  strcpy(filenamepath,"");
  std::string filename="";
  std::string popenstring="/usr/bin/zenity --list --title=\"UV Meter mode\" --radiolist --column=\"Vælg\" --column=\"Mode\" \
  FALSE \"None\" \
  FALSE \"Simple\" \
  TRUE \"Dual\"";
  FILE *f = popen(popenstring.c_str(), "r");
  fgets(filenamepath, 1024, f);
  if (!(f)) {
    return "";
  }
  fclose(f);
  if (strlen(filenamepath)>0) {
    filename = filenamepath;
  }
  return(filename);
}



// ****************************************************************************************
//
// select movie type
//
// ****************************************************************************************


std::string film_oversigt_typem::select_movie_type() {
  char filenamepath[1024];
  strcpy(filenamepath,"");
  std::string filename="";
  std::string popenstring="/usr/bin/zenity --list --title=\"Vælg en værdi\" --radiolist --column=\"Vælg\" --column=\"Type\" \
  FALSE \"Horror\" \
  TRUE \"Action\" \
  FALSE \"Science fiction\" \
  FALSE \"Thriller\" \
  FALSE \"Western\" \
  FALSE \"Comedy\" \
  FALSE \"Drama\" \
  FALSE \"Romance\" \
  FALSE \"Fantasy\" \
  FALSE \"Crime film\" \
  FALSE \"Animation\" \
  FALSE \"Documentary\" \
  FALSE \"Comedy\" \
  FALSE \"Adventure\" \
  FALSE \"Musical\" \
  FALSE \"Fantasy\" \
  FALSE \"Disaster\" \
  FALSE \"Crime\" \
  FALSE \"War\" \
  FALSE \"Horror\"";
  FILE *f = popen(popenstring.c_str(), "r");
  fgets(filenamepath, 1024, f);
  if (!(f)) {
    return "";
  }
  fclose(f);
  if (strlen(filenamepath)>0) {
    filename = filenamepath;
  }
  return(filename);
}


// ****************************************************************************************
//
// update filmcoverfile in db
//
// ****************************************************************************************


bool film_oversigt_typem::update_movierec_in_db(int recnr) {
  std::string sql_update;
  MYSQL_RES *res;
  MYSQL *conn;
  MYSQL_ROW row;
  conn=mysql_init(NULL);
  if (conn) {
    mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, "mythtvcontroller", 0, NULL, 0);
    sql_update = "update videometadata set coverfile='";
    sql_update = sql_update + filmoversigt[recnr].getfilmcoverfile();
    sql_update = sql_update + "' where filename='";
    sql_update = sql_update + filmoversigt[recnr].getfilmfilename();
    sql_update = sql_update + "'";
    mysql_query(conn,sql_update.c_str());
    res = mysql_store_result(conn);
    mysql_close(conn);
    return(true);
  }
  return(false);
}

// ****************************************************************************************
//
// updatedb all
//
// ****************************************************************************************
std::string escapeSql(MYSQL* db, const std::string& text) {
    std::string result(text.size() * 2 + 1, '\0');
    unsigned long length = mysql_real_escape_string(db,result.data(),text.c_str(),text.size());
    result.resize(length);
    return result;
}

bool film_oversigt_typem::update_movierec_in_db_all(int recnr) {
  std::string sql_update;
  MYSQL_RES *res;
  MYSQL *conn;
  MYSQL_ROW row;
  conn=mysql_init(NULL);
  if (conn) {
    mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, "mythtvcontroller", 0, NULL, 0);
    sql_update = "update videometadata set coverfile='";
    sql_update = sql_update + filmoversigt[recnr].getfilmcoverfile();    
    sql_update = sql_update + "', title='";
    sql_update = sql_update + filmoversigt[recnr].getfilmtitle(); 
    sql_update = sql_update + "', year=";
    sql_update = sql_update + std::to_string(filmoversigt[recnr].getfilmaar());
    sql_update = sql_update + ", length=";
    sql_update = sql_update + std::to_string(filmoversigt[recnr].getfilmlength());

    sql_update = sql_update + ", userrating='";
    sql_update = sql_update + std::to_string(filmoversigt[recnr].getfilmrating());
    sql_update = sql_update + "', category=";
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Horror")==0) sql_update = sql_update + "1"; else 
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Action")==0) sql_update = sql_update + "2"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Science fiction")==0) sql_update = sql_update + "3"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Thriller")==0) sql_update = sql_update + "4"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Western")==0) sql_update = sql_update + "5"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Comedy")==0) sql_update = sql_update + "6"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Drama")==0) sql_update = sql_update + "7"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Romance")==0) sql_update = sql_update + "8"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Fantasy")==0) sql_update = sql_update + "9"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Crime film")==0) sql_update = sql_update + "10"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Animation")==0) sql_update = sql_update + "11"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Documentary")==0) sql_update = sql_update + "12"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Drama")==0) sql_update = sql_update + "13"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Comedy")==0) sql_update = sql_update + "14"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Adventure")==0) sql_update = sql_update + "15"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Musical")==0) sql_update = sql_update + "16"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Fantasy")==0) sql_update = sql_update + "17"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Disaster")==0) sql_update = sql_update + "18"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"Crime")==0) sql_update = sql_update + "19"; else
    if (strcmp(filmoversigt[recnr].getfilmgenre(),"War")==0) sql_update = sql_update + "20";
    else sql_update = sql_update + "0";

    sql_update = sql_update + ", subtitle='";
    sql_update = sql_update + escapeSql(conn, filmoversigt[recnr].getfilmsubtitle());
    sql_update = sql_update + "'";

    sql_update = sql_update + " where filename='"; 
    sql_update = sql_update + filmoversigt[recnr].getfilmfilename();
    sql_update = sql_update + "'";
    mysql_query(conn,sql_update.c_str());
    res = mysql_store_result(conn);
    mysql_close(conn);
    return(true);
  }
  return(false);
}



// ****************************************************************************************
//
// create db tables
//
// ****************************************************************************************

bool film_oversigt_typem::createdb(MYSQL *conn) {
  std::string sql_update;
  MYSQL_RES *res;
  if (!conn) return(false);
  sql_update = "create table IF NOT EXISTS videometadata(intid int NOT NULL AUTO_INCREMENT PRIMARY KEY, title varchar(120), subtitle text, tagline varchar(255), director varchar(128), studio varchar(128), plot text, rating varchar(128), inetref  varchar(255), collectionref int, homepage text,year int, releasedate date, userrating float, length int, playcount int, season int, episode int,showlevel int, filename text,hash varchar(128), coverfile text, childid int, browse int, watched int, processed int, playcommand varchar(255), category int, trailer text,host text, screenshot text, banner text, fanart text,insertdate timestamp, contenttype int, bitrate int , width int , high int, fsize bigint, fformat varchar(150))";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "create table IF NOT EXISTS videocategory(intid int NOT NULL AUTO_INCREMENT PRIMARY KEY, category varchar(128))";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "create table IF NOT EXISTS videogenre(intid int NOT NULL AUTO_INCREMENT PRIMARY KEY, genre varchar(128))";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "create table IF NOT EXISTS videocountry(intid int NOT NULL AUTO_INCREMENT PRIMARY KEY, country varchar(128))";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "create table IF NOT EXISTS videocollection(intid int NOT NULL AUTO_INCREMENT PRIMARY KEY, title varchar(256), contenttype int, plot text,network varchar(128), collectionref varchar(128), certification varchar(128), genre varchar(128),releasedate date, language varchar(10),status varchar(64), rating float, ratingcount int, runtime int, banner text,fanart text,coverart text)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "create table IF NOT EXISTS videopathinfo(intid int NOT NULL AUTO_INCREMENT PRIMARY KEY, path text, contenttype int, collectionref int,recurse  int)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "create table IF NOT EXISTS videotypes(intid int NOT NULL AUTO_INCREMENT PRIMARY KEY, extension varchar(128),playcommand varchar(255), f_ignore int,  use_default int)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'txt','',1,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'log','',1,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'mpg','',0,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'avi','',0,1)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'vob','',0,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'mpeg','',0,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'VIDEO_TS','',0,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'iso','',0,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'img','',0,0)";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videotypes values (0,'mkv','',0,1)";
  res = mysql_store_result(conn);
  // video category
  sql_update = "insert into videocategory values (1,'Horror')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (2,'Action')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (3,'Science fiction')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (4,'Thriller')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (5,'Western')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (6,'Comedy')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (7,'Drama')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (8,'Romance')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (9,'Fantasy')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (10,'Crime film')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (11,'Animation')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (12,'Documentary')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (13,'Drama')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (14,'Comedy')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (15,'Adventure')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (16,'Musical')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (17,'Fantasy')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (18,'Disaster')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (19,'Crime')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (20,'War')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  sql_update = "insert into videocategory values (21,'Horror')";
  mysql_query(conn,sql_update.c_str());
  res = mysql_store_result(conn);
  return(true);
}



// ****************************************************************************************
//
// Overloaded function.
// loading film oversigt
// create if not exist (mythtv/internal)
//
// ****************************************************************************************


int film_oversigt_typem::opdatere_film_oversigt(bool forceupdate) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_RES *res_update;
  MYSQL_ROW row;
  std::string mainsqlselect;
  std::string sql_update;
  std::string moviepath;
  std::string moviepathcheck;
  std::string ssqlselect;
  bool dbexist=false;
  DIR *dirp=NULL;
  DIR *subdirp=NULL;
  struct dirent *moviefil=NULL;
  struct dirent *submoviefil=NULL;
  struct stat statbuffer;
  char *ext;
  char movietitle[200];
  std::string statfilename;
  char filename[256];
  bool nostat=false;
  bool fundet;
  bool film_ok;
  bool firsttime=false;
  long delrecid;
  std::string sqlselect;
  unsigned int del_rec_nr;
  float movieuserrating=1.0f;
  int movielength=0;
  int recnr=0;
  int movieyear=2000;
  string coverfile;
  string dato;
  string thismoviepathdir;
  FILE *filhandle;
  unsigned int filepathsize;
  char *file_to_check_path;
  bool is_db_updated_then_do_clean_up=false;
  std::time_t t = std::time(0);   // get time now
  std::tm* now = std::localtime(&t);
  filmoversigt.clear();
  filmoversigt_antal=0;
  // mysql stuf
  int checkdirexist=0;
  write_logfile(logfile,(char *) "Opdatere Film oversigt fra db :");
  mainsqlselect = fmt::format("SELECT videometadata.intid,title,filename,coverfile,length,year,rating,userrating,plot,inetref,videocategory.category,bitrate,width,high,fsize,fformat,subtitle,insertdate from videometadata left join videocategory on videometadata.category=videocategory.intid order by insertdate desc,title");
  conn=mysql_init(NULL);
  if (conn) {
    mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, "mythtvcontroller", 0, NULL, 0);
    sql_update = "select table_schema as database_name,count(*) as tables from information_schema.tables where table_type = 'BASE TABLE' and table_schema in ('mythtvcontroller') group by table_schema order by table_schema";
    mysql_query(conn,sql_update.c_str());
    res = mysql_store_result(conn);
    if (res) {
      while ((row = mysql_fetch_row(res)) != NULL) {
        if (atoi(row[1])>=31) dbexist=true; else dbexist=false;
      }
    } else dbexist=false;
    if (!(dbexist)) {
      dbexist=createdb(conn);                                                               // create db if not exist
      firsttime=true;
    } else dbexist=false;
    if ((firsttime) || (forceupdate)) {

      if (forceupdate) {
        write_logfile(logfile,(char *) "Force update moviedb, delete all records in db");
        mysql_query(conn,"delete from videometadata");
        res = mysql_store_result(conn);
      }


      dirp=opendir(configmoviepath);
      if (dirp==NULL) {
        printf("No %s dir found \nOpen dir error \n",configmoviepath);
      }
      if ((conn) && (dirp)) {
        while (moviefil = readdir(dirp)) {
          t = std::time(0);                                                 // get time now
          now = std::localtime(&t);
          if ((strcmp(moviefil->d_name,".")!=0) && (strcmp(moviefil->d_name,"..")!=0)) {
            // save path for later use in db insert
            thismoviepathdir = configmoviepath;            
            // thismoviepathdir = thismoviepathdir + "/";
            thismoviepathdir = thismoviepathdir + moviefil->d_name;
            ext = strrchr(moviefil->d_name, '.');
            if (ext) {
              strcpy(filename,moviefil->d_name);
            }
            // get title from dir/file name
            strcpy(movietitle,filename);
            statfilename=configmoviepath;
            statfilename=statfilename + "/";
            statfilename=statfilename + moviefil->d_name;
            if (stat(statfilename.c_str(),&statbuffer)==-1) {
              // perror("stat");
              // exit(EXIT_FAILURE);
              nostat=true;
            }
            // if dir
            if ((nostat==false) && ((statbuffer.st_mode & S_IFMT)==S_IFDIR)) {
              // it a dir opendir and find files
              subdirp=opendir(statfilename.c_str());
              film_ok=false;
              while (submoviefil = readdir(subdirp)) {
                ext = strrchr(submoviefil->d_name, '.');
                if (ext) {
                  film_ok=false;
                  if (strcmp(ext,".avi")==0) film_ok=true;
                  if (strcmp(ext,".mp4")==0) film_ok=true;
                  if (strcmp(ext,".mkv")==0) film_ok=true;
                  if (strcmp(ext,".mov")==0) film_ok=true;
                  if (strcmp(ext,".wmv")==0) film_ok=true;
                  if (strcmp(ext,".mpeg")==0) film_ok=true;
                  if (strcmp(ext,".ogv")==0) film_ok=true;
                  if (strcmp(ext,".iso")==0) film_ok=true;
                  if (strcmp(ext,".ISO")==0) film_ok=true;
                  if (strcmp(ext,".ISO")==0) film_ok=true;
                  if (film_ok) {
                    // name title
                    strcpy(movietitle,submoviefil->d_name);
                    ext = strrchr(movietitle, '.');
                    if (ext) {
                      *ext='\0';
                    }
                    // check for '\n' in the end of the string and remove it
                    if (movietitle[strlen(movietitle)-2]=='\n') movietitle[strlen(movietitle)-2]=0;
                    
                    moviepath=moviefil->d_name;
                    moviepath=moviepath + "/";
                    moviepath=submoviefil->d_name;          
                    moviepathcheck=configmoviepath;
                    if (moviepathcheck.back()!='/') moviepathcheck=moviepathcheck + "/";

                    moviepathcheck = moviepathcheck + moviefil->d_name;                     // dir name 
                    moviepathcheck = moviepathcheck + "/";
                    moviepathcheck = moviepathcheck + submoviefil->d_name;                     // get full filename
                    // get cover file from movie file name
                    coverfile=configmoviepath;
                    if (coverfile.back()!='/') coverfile=coverfile + "/";
                    coverfile=coverfile + moviefil->d_name;                        // path
                    coverfile=coverfile + "/";
                    coverfile=coverfile + submoviefil->d_name;                      // add file name
                    size_t lastindex = coverfile.find_last_of("."); 
                    string tmpcovername = coverfile.substr(0, lastindex); 
                    coverfile=tmpcovername;
                    coverfile=coverfile + ".jpg";
                    if (!(file_exists(coverfile.c_str()))) {
                      // cover file name do not exist do make name as cover.jpg else no cover
                      coverfile=configmoviepath;
                      if (coverfile.back()!='/') coverfile=coverfile + "/";
                      coverfile=coverfile + moviefil->d_name;                        // path
                      coverfile=coverfile + "/";
                      coverfile=coverfile + "cover.jpg";
                      if (!(file_exists(coverfile.c_str()))) {
                        coverfile="";
                      }
                    }
                    fundet=false;
                    del_rec_nr=0;
                    sqlselect="select intid from videometadata where filename like '%%";
                    sqlselect=sqlselect + submoviefil->d_name;
                    sqlselect=sqlselect + "%%' limit 1";
                    mysql_query(conn,sqlselect.c_str());
                    res = mysql_store_result(conn);
                    if (res) {
                      while ((row = mysql_fetch_row(res)) != NULL) {
                        fundet=true;
                        del_rec_nr=atoi(row[0]);
                      }
                    }
                    // write debug log
                    if (fundet) sprintf(debuglogdata,"Checking/Replace movietitle '%s'",movietitle);
                    else sprintf(debuglogdata,"Checking/Insert movietitle '%s'",movietitle);
                    write_logfile(logfile,(char *) debuglogdata);
                    // check if record exist (video file exist)
                    if ((fundet) && (del_rec_nr)) {
                      if (!(file_exists(moviepathcheck.c_str()))) {
                        ssqlselect = fmt::format("delete from videometadata where intid={} limit 1",del_rec_nr);
                        mysql_query(conn,ssqlselect.c_str());
                        res = mysql_store_result(conn);
                      }
                    }
                    if (!(fundet)) {
                      // update movie info
                      dato=to_string(now->tm_year + 1900);
                      dato=dato + "-";
                      dato=dato + to_string(now->tm_mon + 1);
                      dato=dato + "-";
                      dato=dato + to_string(now->tm_mday);
                      dato=dato + " ";
                      dato=dato + to_string(now->tm_hour);
                      dato=dato + ":";
                      dato=dato + to_string(now->tm_min);
                      dato=dato + ":";
                      dato=dato + to_string(now->tm_sec);
                      ssqlselect = fmt::format("insert into videometadata(intid , title, subtitle, tagline, director, studio, plot, rating, inetref, collectionref, homepage, year, releasedate, userrating, length, playcount, season, episode,showlevel, filename,hash, coverfile, childid, browse, watched, processed, playcommand, category, trailer, host, screenshot, banner, fanart,insertdate, contenttype) values (0,'{}','{}','','director','','{}','','{}',0,'',{},'2016-12-31',{:2.5f},{},0,0,0,0,'{}','hash','{}',0,0,0,0,'playcommand',0,'','','','','','{}',0)",movietitle,"moviesubtitle","movieplot","movieimdb",movieyear,movieuserrating,movielength ,moviepathcheck.c_str(),coverfile.c_str(),dato.c_str());
                      recnr++;
                      mysql_query(conn,"set NAMES 'utf8'");
                      res = mysql_store_result(conn);
                      mysql_query(conn,ssqlselect.c_str());
                      res = mysql_store_result(conn);
                      if (mysql_error(conn)) {
                        write_logfile(logfile,(char *) "Mysql error 'insert into videometadata'");
                      }
                      ssqlselect = fmt::format("insert into videopathinfo(intid, path, contenttype, collectionref , recurse) values (0,'{}',0,0,0)",thismoviepathdir.c_str());
                      mysql_query(conn,ssqlselect.c_str());
                      res = mysql_store_result(conn);
                      if (mysql_error(conn)) {
                        write_logfile(logfile,(char *) "Mysql error 'insert into videpathinfo'");
                      }
                    }
                  }
                }
              }
            } else if ((statbuffer.st_mode & S_IFMT)==S_IFREG) {                        // if file
              // if file get ext of filename
              ext = strrchr(moviefil->d_name, '.');
              if (ext) {
                film_ok=false;
                if (strcmp(ext,".avi")==0) film_ok=true;
                if (strcmp(ext,".mp4")==0) film_ok=true;
                if (strcmp(ext,".mkv")==0) film_ok=true;
                if (strcmp(ext,".iso")==0) film_ok=true;
                if (strcmp(ext,".ISO")==0) film_ok=true;
                if (film_ok) {
                  strcpy(movietitle,moviefil->d_name);
                  // name title
                  ext = strrchr(movietitle, '.');
                  if (ext) {
                    *ext='\0';
                  }
                  // make cover file name if exist. (movie file name (no ext) + jpg)
                  coverfile=configmoviepath;
                  if (coverfile.back()!='/') coverfile=coverfile + "/";
                  coverfile=coverfile + moviefil->d_name;
                  size_t lastindex = coverfile.find_last_of("."); 
                  string tmpcovername = coverfile.substr(0, lastindex); 
                  coverfile=tmpcovername;                                           // get name - ext
                  coverfile=coverfile + ".jpg";
                  if (!(file_exists(coverfile.c_str()))) {
                    coverfile=configmoviepath;
                    if (coverfile.back()!='/') coverfile=coverfile + "/";
                    coverfile=coverfile + moviefil->d_name;
                    size_t lastindex = coverfile.find_last_of("."); 
                    string tmpcovername = coverfile.substr(0, lastindex); 
                    coverfile=tmpcovername;                                           // get name - ext
                    coverfile=coverfile + ".png";
                  }
                  if (!(file_exists(coverfile.c_str()))) {
                    coverfile=configmoviepath;
                    if (coverfile.back()!='/') coverfile=coverfile + "/";
                    coverfile=coverfile + "cover.jpg";
                    if (!(file_exists(coverfile.c_str()))) {
                      coverfile=configmoviepath;
                      if (coverfile.back()!='/') coverfile=coverfile + "/";
                      coverfile=coverfile + "cover.png";
                      if (!(file_exists(coverfile.c_str()))) coverfile="";
                    }
                  }
                  // strcpy(moviepath1,moviefil->d_name);                         // get full filename
                  moviepath=moviefil->d_name;
                  fundet=false;
                  del_rec_nr=0;

                  sqlselect="select intid from videometadata where title like '%%";
                  sqlselect=sqlselect + movietitle;
                  sqlselect=sqlselect + "%%' and filename like '%%";
                  sqlselect=sqlselect + moviefil->d_name;
                  sqlselect=sqlselect + "%%' limit 1";

                  mysql_query(conn,sqlselect.c_str());
                  res = mysql_store_result(conn);
                  if (res) {
                    while ((row = mysql_fetch_row(res)) != NULL) {
                      fundet=true;
                      del_rec_nr=atoi(row[0]);
                    }
                  }
                  // write debug log
                  if (fundet) sprintf(debuglogdata,"Checking/Replace movietitle %s \n",movietitle);
                  else sprintf(debuglogdata,"Insert movietitle %s \n",movietitle);
                  write_logfile(logfile,(char *) debuglogdata);
                  // findes filmen i db i forvejen så slet den og opret den igen
                  // ellers bare opret den
                  // dette skal gøres hvis dir eller fil navn ændre sig
                  if ((fundet) && (del_rec_nr)) {
                    if (!(file_exists(moviepathcheck.c_str()))) {
                      // sprintf(sqlselect,"delete from videometadata where intid=%d limit 1",del_rec_nr);
                      ssqlselect = fmt::format("delete from videometadata where intid={} limit 1",del_rec_nr);                        
                      mysql_query(conn,ssqlselect.c_str());
                      res = mysql_store_result(conn);
                    }
                  }
                  // add to db again 
                  if (!(fundet)) {
                    dato=to_string(now->tm_year + 1900);
                    dato=dato + "-";
                    dato=dato + to_string(now->tm_mon + 1);
                    dato=dato + "-";
                    dato=dato + to_string(now->tm_mday);
                    dato=dato + " ";
                    dato=dato + to_string(now->tm_hour);
                    dato=dato + ":";
                    dato=dato + to_string(now->tm_min);
                    dato=dato + ":";
                    dato=dato + to_string(now->tm_sec);
                    // sprintf(sqlselect,"insert into videometadata(intid , title, subtitle, tagline, director, studio, plot, rating, inetref, collectionref, homepage, year, releasedate, userrating, length, playcount, season, episode,showlevel, filename,hash, coverfile, childid, browse, watched, processed, playcommand, category, trailer, host, screenshot, banner, fanart,insertdate, contenttype, bitrate , width , high, fsize) values (0,'%s','%s','','director','','%s','','%s',0,'',%d,'2016-12-31',%2.5f,%d,0,0,0,0,'%s','hash','%s',0,0,0,0,'playcommand',0,'','','','','','%s',0,%d,%d,%d,%d,%d)", movietitle,"moviesubtitle","movieplot","movieimdb",movieyear,movieuserrating,movielength ,moviepath.c_str(),coverfile.c_str(),dato.c_str(),0,0,0,0,"");
                    ssqlselect = fmt::format("insert into videometadata(intid , title, subtitle, tagline, director, studio, plot, rating, inetref, collectionref, homepage, year, releasedate, userrating, length, playcount, season, episode,showlevel, filename,hash, coverfile, childid, browse, watched, processed, playcommand, category, trailer, host, screenshot, banner, fanart,insertdate, contenttype, bitrate , width , high, fsize) values (0,'{}','{}','','director','','{}','','{}',0,'',{},'2016-12-31',{:2.5f},{},0,0,0,0,'{}','hash','{}',0,0,0,0,'playcommand',0,'','','','','','{}',0,{},{},{},{},{})",movietitle,"moviesubtitle","movieplot","movieimdb",movieyear,movieuserrating,movielength ,moviepath.c_str(),coverfile.c_str(),dato.c_str(),0,0,0,0,"");
                    recnr++;
                    fprintf(stderr, "Movie db update %2d title %s \n",recnr,movietitle);
                    //mysql_query(conn,"set NAMES 'utf8'");
                    //res = mysql_store_result(conn);
                    mysql_query(conn,ssqlselect.c_str());
                    res = mysql_store_result(conn);
                    if (mysql_error(conn)) {
                      string tmplog;
                      write_logfile(logfile,(char *) "Mysql error.");
                      tmplog="Mysql error :";
                      tmplog=tmplog + mysql_error(conn);
                      write_logfile(logfile,(char *) tmplog.c_str());
                      // printf("%s\n",mysql_error(conn));
                      // exit(0);
                    }
                  }
                }
              } else {
                // not file
              }
            }
          }
        } // end while readdir
      }
    }
    mysql_query(conn,mainsqlselect.c_str());
    res = mysql_store_result(conn);
    if (res) {
      while (((row = mysql_fetch_row(res)) != NULL)) {
        film_oversigt_type new_movie;
        is_db_updated_then_do_clean_up=true;
        // new_movie.resetfilm();
        /* Felt nr from db call
        0 SELECT videometadata.intid 
        1 title
        2 filename
        3 coverfile
        4 length,
        5 year,
        6 rating,
        7 userrating,
        8 plot,
        9 inetref,
        10 videocategory.category,
        11 bitrate,
        12 width,
        13 high,
        14 fsize,
        15 fformat
        16 sub_title
        17 insertdate
        */
        if (row[0]) new_movie.setfilmid(atoi(row[0]));
        if (row[1]) new_movie.setfilmtitle(row[1]);
        if (row[2]) new_movie.setfilmfilename(row[2]);	                 // fil navn på film
        if (row[3]) new_movie.setfilmcoverfile(row[3]);				           // fil navn på cover fil
        if (row[4]) new_movie.setfilmlength(atoi(row[4]));			         // film længde i unsigned int
        if (row[5]) new_movie.setfilmaar(atoi(row[5]));
        if (row[6]) new_movie.setimdbfilmrating(row[6]);	               // rating hmm imdb ?
        if (row[7]) new_movie.setfilmrating(atoi(row[7]));          		 // user rating
        if (row[8]) new_movie.setfilmsubtitle(row[8]);                   // hent film beskrivelse
        if (row[9]) new_movie.setfilmimdbnummer(row[9]);
        if (row[10]) new_movie.setfilmgenre(row[10]); else new_movie.setfilmgenre((char *) "None");
        if (row[11]) {
          if (strlen(row[11])>0) new_movie.setBitrate(atoi(row[11]));
          if (strlen(row[12])>0) new_movie.setWidth(atoi(row[12]));
          if (strlen(row[13])>0) new_movie.setHigh(atoi(row[13]));
          if (strlen(row[14])>0) new_movie.setSize(atoll(row[14]));
          if (strlen(row[15])>0) new_movie.setFormat(row[15]);
        }
        if (row[16]) new_movie.setfilmsubtitle(row[16]);
        if (row[17]) {
          struct tm tidpunkt;
          strptime((char *) row[17], "%Y-%m-%d %H:%M:%S", &tidpunkt); 
          new_movie.setins_date(&tidpunkt);
        }
        if (strcmp(new_movie.getFormat(),"")==0) {
          if (new_movie.get_media_info_from_file((char *) row[2])) {
            sql_update = fmt::format("update videometadata set length={},bitrate={},width={},high={},fsize={},fformat='{}' where filename like '{}'",new_movie.getfilmlength(),new_movie.getBitrate(), new_movie.getWidth() ,new_movie.getHigh(), new_movie.getSize(), new_movie.getFormat() ,row[2]);
            printf("update movie %s \n",row[1]);
            mysql_query(conn,sql_update.c_str());
            res_update = mysql_store_result(conn);
          }
        }
        filmoversigt.push_back(new_movie);
      }
      // printf("filmoversigt.size() = %d \n",filmoversigt.size());
    }
    // check if movie is deleted in dir
    if (is_db_updated_then_do_clean_up) {
      mainsqlselect = "SELECT videometadata.intid,filename from videometadata";
      conn=mysql_init(NULL);
      if (conn) {
        filhandle=0;
        filhandle=fopen("movie_cleanup_info.log","r+");
        // if file not exist crete first time
        if (filhandle==NULL) filhandle=fopen("movie_cleanup_info.log","w+");
        mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, "mythtvcontroller", 0, NULL, 0);
        mysql_query(conn,"set NAMES 'utf8'");
        res = mysql_store_result(conn);
        mysql_query(conn,mainsqlselect.c_str());
        res = mysql_store_result(conn);
        if (res) {
          while ((res) && ((row = mysql_fetch_row(res)) != NULL))  {
            filepathsize=strlen(configmoviepath)+strlen(row[1])+1+1;            // + NULL + /
            file_to_check_path=new char[filepathsize];
            if (file_to_check_path) {
              strcpy(file_to_check_path,configmoviepath);                       // make path to file
              strcat(file_to_check_path,"/");
              strcat(file_to_check_path,row[1]);
              if (strlen(file_to_check_path)>1) {
                if (!(file_exists(file_to_check_path))) {
                  fputs("Movie deleted filename ",filhandle);
                  fputs(row[1],filhandle);                                      // write to log file
                  fputs("\n",filhandle);
                  delrecid=atol(row[0]);
                  // delete from db
                  // sprintf(sqlselect,"delete from videometadata where intid=%ld limit 1",delrecid);
                  ssqlselect = fmt::format("delete from videometadata where intid={} limit 1",delrecid);
                  mysql_query(conn,ssqlselect.c_str());
                  res = mysql_store_result(conn);
                }
              }
              delete [] file_to_check_path;                                     // clean up
            }
          }
        }
        if (filhandle) fclose(filhandle);
      } else {
        write_logfile(logfile,(char *) "Can not connect to mysql server.");
      }
    }
    if (filmoversigt.size()>0) this->filmoversigt_antal=filmoversigt.size()-1; else this->filmoversigt_antal=0;
    if (conn) mysql_close(conn);
  }
  movie_oversigt_loaded_nr=0;
  return(1);
}


// ****************************************************************************************
//
// Overloaded function.
// loading film oversigt
// create if not exist (mythtv/internal)
//
// ****************************************************************************************

int film_oversigt_typem::opdatere_film_oversigt() {
  int forceupdate=1;
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_RES *res_update;
  MYSQL_ROW row;
  std::string mainsqlselect;
  std::string sql_update;
  std::string moviepath;
  std::string moviepathcheck;
  std::string ssqlselect;
  bool dbexist=false;
  DIR *dirp=NULL;
  DIR *subdirp=NULL;
  struct dirent *moviefil=NULL;
  struct dirent *submoviefil=NULL;
  struct stat statbuffer;
  char *ext;
  char movietitle[200];
  std::string statfilename;
  char filename[256];
  bool nostat=false;
  bool fundet;
  bool film_ok;
  bool firsttime=false;
  long delrecid;
  std::string sqlselect;
  unsigned int del_rec_nr;
  float movieuserrating=1.0f;
  int movielength=0;
  int recnr=0;
  int movieyear=2000;
  string coverfile;
  string dato;
  string thismoviepathdir;
  FILE *filhandle;
  unsigned int filepathsize;
  char *file_to_check_path;
  bool is_db_updated_then_do_clean_up=false;
  std::time_t t = std::time(0);   // get time now
  std::tm* now = std::localtime(&t);
  filmoversigt.clear();
  filmoversigt_antal=0;
  // mysql stuf
  int checkdirexist=0;
  write_logfile(logfile,(char *) "Opdatere Film oversigt fra db :");
  mainsqlselect = fmt::format("SELECT videometadata.intid,title,filename,coverfile,length,year,rating,userrating,plot,inetref,videocategory.category,bitrate,width,high,fsize,fformat,subtitle,insertdate from videometadata left join videocategory on videometadata.category=videocategory.intid order by insertdate desc,title");
  conn=mysql_init(NULL);
  if (conn) {
    mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, "mythtvcontroller", 0, NULL, 0);
    sql_update = "select table_schema as database_name,count(*) as tables from information_schema.tables where table_type = 'BASE TABLE' and table_schema in ('mythtvcontroller') group by table_schema order by table_schema";
    mysql_query(conn,sql_update.c_str());
    res = mysql_store_result(conn);
    if (res) {
      while ((row = mysql_fetch_row(res)) != NULL) {
        if (atoi(row[1])>=31) dbexist=true; else dbexist=false;
      }
    } else dbexist=false;
    if (!(dbexist)) {
      dbexist=createdb(conn);                                                               // create db if not exist
      firsttime=true;
    } else dbexist=false;
    if ((firsttime) || (forceupdate)) {

      if (forceupdate) {
        write_logfile(logfile,(char *) "Force update moviedb, delete all records in db");
        mysql_query(conn,"delete from videometadata");
        res = mysql_store_result(conn);
      }


      dirp=opendir(configmoviepath);
      if (dirp==NULL) {
        printf("No %s dir found \nOpen dir error \n",configmoviepath);
      }
      if ((conn) && (dirp)) {
        while (moviefil = readdir(dirp)) {
          t = std::time(0);                                                 // get time now
          now = std::localtime(&t);
          if ((strcmp(moviefil->d_name,".")!=0) && (strcmp(moviefil->d_name,"..")!=0)) {
            // save path for later use in db insert
            thismoviepathdir = configmoviepath;            
            // thismoviepathdir = thismoviepathdir + "/";
            thismoviepathdir = thismoviepathdir + moviefil->d_name;
            ext = strrchr(moviefil->d_name, '.');
            if (ext) {
              strcpy(filename,moviefil->d_name);
            }
            // get title from dir/file name
            strcpy(movietitle,filename);
            statfilename=configmoviepath;
            statfilename=statfilename + "/";
            statfilename=statfilename + moviefil->d_name;
            if (stat(statfilename.c_str(),&statbuffer)==-1) {
              // perror("stat");
              // exit(EXIT_FAILURE);
              nostat=true;
            }
            // if dir
            if ((nostat==false) && ((statbuffer.st_mode & S_IFMT)==S_IFDIR)) {
              // it a dir opendir and find files
              subdirp=opendir(statfilename.c_str());
              film_ok=false;
              while (submoviefil = readdir(subdirp)) {
                ext = strrchr(submoviefil->d_name, '.');
                if (ext) {
                  film_ok=false;
                  if (strcmp(ext,".avi")==0) film_ok=true;
                  if (strcmp(ext,".mp4")==0) film_ok=true;
                  if (strcmp(ext,".mkv")==0) film_ok=true;
                  if (strcmp(ext,".mov")==0) film_ok=true;
                  if (strcmp(ext,".wmv")==0) film_ok=true;
                  if (strcmp(ext,".mpeg")==0) film_ok=true;
                  if (strcmp(ext,".ogv")==0) film_ok=true;
                  if (strcmp(ext,".iso")==0) film_ok=true;
                  if (strcmp(ext,".ISO")==0) film_ok=true;
                  if (film_ok) {
                    // name title
                    strcpy(movietitle,submoviefil->d_name);
                    ext = strrchr(movietitle, '.');
                    if (ext) {
                      *ext='\0';
                    }
                    // check for '\n' in the end of the string and remove it
                    if (movietitle[strlen(movietitle)-2]=='\n') movietitle[strlen(movietitle)-2]=0;
                    
                    moviepath=moviefil->d_name;
                    moviepath=moviepath + "/";
                    moviepath=submoviefil->d_name;          
                    moviepathcheck=configmoviepath;
                    if (moviepathcheck.back()!='/') moviepathcheck=moviepathcheck + "/";

                    moviepathcheck = moviepathcheck + moviefil->d_name;                     // dir name 
                    moviepathcheck = moviepathcheck + "/";
                    moviepathcheck = moviepathcheck + submoviefil->d_name;                     // get full filename
                    // get cover file from movie file name
                    coverfile=configmoviepath;
                    if (coverfile.back()!='/') coverfile=coverfile + "/";
                    coverfile=coverfile + moviefil->d_name;                        // path
                    coverfile=coverfile + "/";
                    coverfile=coverfile + submoviefil->d_name;                      // add file name
                    size_t lastindex = coverfile.find_last_of("."); 
                    string tmpcovername = coverfile.substr(0, lastindex); 
                    coverfile=tmpcovername;
                    coverfile=coverfile + ".jpg";
                    if (!(file_exists(coverfile.c_str()))) {
                      // cover file name do not exist do make name as cover.jpg else no cover
                      coverfile=configmoviepath;
                      if (coverfile.back()!='/') coverfile=coverfile + "/";
                      coverfile=coverfile + moviefil->d_name;                        // path
                      coverfile=coverfile + "/";
                      coverfile=coverfile + "cover.jpg";
                      if (!(file_exists(coverfile.c_str()))) {
                        coverfile="";
                      }
                    }
                    fundet=false;
                    del_rec_nr=0;
                    sqlselect="select intid from videometadata where filename like '%%";
                    sqlselect=sqlselect + submoviefil->d_name;
                    sqlselect=sqlselect + "%%' limit 1";
                    mysql_query(conn,sqlselect.c_str());
                    res = mysql_store_result(conn);
                    if (res) {
                      while ((row = mysql_fetch_row(res)) != NULL) {
                        fundet=true;
                        del_rec_nr=atoi(row[0]);
                      }
                    }
                    // write debug log
                    if (fundet) sprintf(debuglogdata,"Checking/Replace movietitle '%s'",movietitle);
                    else sprintf(debuglogdata,"Checking/Insert movietitle '%s'",movietitle);
                    write_logfile(logfile,(char *) debuglogdata);
                    // check if record exist (video file exist)
                    if ((fundet) && (del_rec_nr)) {
                      if (!(file_exists(moviepathcheck.c_str()))) {
                        ssqlselect = fmt::format("delete from videometadata where intid={} limit 1",del_rec_nr);
                        mysql_query(conn,ssqlselect.c_str());
                        res = mysql_store_result(conn);
                      }
                    }
                    if (!(fundet)) {
                      // update movie info
                      dato=to_string(now->tm_year + 1900);
                      dato=dato + "-";
                      dato=dato + to_string(now->tm_mon + 1);
                      dato=dato + "-";
                      dato=dato + to_string(now->tm_mday);
                      dato=dato + " ";
                      dato=dato + to_string(now->tm_hour);
                      dato=dato + ":";
                      dato=dato + to_string(now->tm_min);
                      dato=dato + ":";
                      dato=dato + to_string(now->tm_sec);
                      ssqlselect = fmt::format("insert into videometadata(intid , title, subtitle, tagline, director, studio, plot, rating, inetref, collectionref, homepage, year, releasedate, userrating, length, playcount, season, episode,showlevel, filename,hash, coverfile, childid, browse, watched, processed, playcommand, category, trailer, host, screenshot, banner, fanart,insertdate, contenttype) values (0,'{}','{}','','director','','{}','','{}',0,'',{},'2016-12-31',{:2.5f},{},0,0,0,0,'{}','hash','{}',0,0,0,0,'playcommand',0,'','','','','','{}',0)",movietitle,"moviesubtitle","movieplot","movieimdb",movieyear,movieuserrating,movielength ,moviepathcheck.c_str(),coverfile.c_str(),dato.c_str());
                      recnr++;
                      mysql_query(conn,"set NAMES 'utf8'");
                      res = mysql_store_result(conn);
                      mysql_query(conn,ssqlselect.c_str());
                      res = mysql_store_result(conn);
                      if (mysql_error(conn)) {
                        write_logfile(logfile,(char *) "Mysql error 'insert into videometadata'");
                      }
                      ssqlselect = fmt::format("insert into videopathinfo(intid, path, contenttype, collectionref , recurse) values (0,'{}',0,0,0)",thismoviepathdir.c_str());
                      mysql_query(conn,ssqlselect.c_str());
                      res = mysql_store_result(conn);
                      if (mysql_error(conn)) {
                        write_logfile(logfile,(char *) "Mysql error 'insert into videpathinfo'");
                      }
                    }
                  }
                }
              }
            } else if ((statbuffer.st_mode & S_IFMT)==S_IFREG) {                        // if file
              // if file get ext of filename
              ext = strrchr(moviefil->d_name, '.');
              if (ext) {
                film_ok=false;
                if (strcmp(ext,".avi")==0) film_ok=true;
                if (strcmp(ext,".mp4")==0) film_ok=true;
                if (strcmp(ext,".mkv")==0) film_ok=true;
                if (strcmp(ext,".iso")==0) film_ok=true;
                if (strcmp(ext,".ISO")==0) film_ok=true;
                if (film_ok) {
                  strcpy(movietitle,moviefil->d_name);
                  // name title
                  ext = strrchr(movietitle, '.');
                  if (ext) {
                    *ext='\0';
                  }
                  // make cover file name if exist. (movie file name (no ext) + jpg)
                  coverfile=configmoviepath;
                  if (coverfile.back()!='/') coverfile=coverfile + "/";
                  coverfile=coverfile + moviefil->d_name;
                  size_t lastindex = coverfile.find_last_of("."); 
                  string tmpcovername = coverfile.substr(0, lastindex); 
                  coverfile=tmpcovername;                                           // get name - ext
                  coverfile=coverfile + ".jpg";
                  if (!(file_exists(coverfile.c_str()))) {
                    coverfile=configmoviepath;
                    if (coverfile.back()!='/') coverfile=coverfile + "/";
                    coverfile=coverfile + moviefil->d_name;
                    size_t lastindex = coverfile.find_last_of("."); 
                    string tmpcovername = coverfile.substr(0, lastindex); 
                    coverfile=tmpcovername;                                           // get name - ext
                    coverfile=coverfile + ".png";
                  }
                  if (!(file_exists(coverfile.c_str()))) {
                    coverfile=configmoviepath;
                    if (coverfile.back()!='/') coverfile=coverfile + "/";
                    coverfile=coverfile + "cover.jpg";
                    if (!(file_exists(coverfile.c_str()))) {
                      coverfile=configmoviepath;
                      if (coverfile.back()!='/') coverfile=coverfile + "/";
                      coverfile=coverfile + "cover.png";
                      if (!(file_exists(coverfile.c_str()))) coverfile="";
                    }
                  }
                  // strcpy(moviepath1,moviefil->d_name);                         // get full filename
                  moviepath=moviefil->d_name;
                  fundet=false;
                  del_rec_nr=0;

                  sqlselect="select intid from videometadata where title like '%%";
                  sqlselect=sqlselect + movietitle;
                  sqlselect=sqlselect + "%%' and filename like '%%";
                  sqlselect=sqlselect + moviefil->d_name;
                  sqlselect=sqlselect + "%%' limit 1";

                  mysql_query(conn,sqlselect.c_str());
                  res = mysql_store_result(conn);
                  if (res) {
                    while ((row = mysql_fetch_row(res)) != NULL) {
                      fundet=true;
                      del_rec_nr=atoi(row[0]);
                    }
                  }
                  // write debug log
                  if (fundet) sprintf(debuglogdata,"Checking/Replace movietitle %s \n",movietitle);
                  else sprintf(debuglogdata,"Insert movietitle %s \n",movietitle);
                  write_logfile(logfile,(char *) debuglogdata);
                  // findes filmen i db i forvejen så slet den og opret den igen
                  // ellers bare opret den
                  // dette skal gøres hvis dir eller fil navn ændre sig
                  if ((fundet) && (del_rec_nr)) {
                    if (!(file_exists(moviepathcheck.c_str()))) {
                      // sprintf(sqlselect,"delete from videometadata where intid=%d limit 1",del_rec_nr);
                      ssqlselect = fmt::format("delete from videometadata where intid={} limit 1",del_rec_nr);                        
                      mysql_query(conn,ssqlselect.c_str());
                      res = mysql_store_result(conn);
                    }
                  }
                  // add to db again 
                  if (!(fundet)) {
                    dato=to_string(now->tm_year + 1900);
                    dato=dato + "-";
                    dato=dato + to_string(now->tm_mon + 1);
                    dato=dato + "-";
                    dato=dato + to_string(now->tm_mday);
                    dato=dato + " ";
                    dato=dato + to_string(now->tm_hour);
                    dato=dato + ":";
                    dato=dato + to_string(now->tm_min);
                    dato=dato + ":";
                    dato=dato + to_string(now->tm_sec);
                    // sprintf(sqlselect,"insert into videometadata(intid , title, subtitle, tagline, director, studio, plot, rating, inetref, collectionref, homepage, year, releasedate, userrating, length, playcount, season, episode,showlevel, filename,hash, coverfile, childid, browse, watched, processed, playcommand, category, trailer, host, screenshot, banner, fanart,insertdate, contenttype, bitrate , width , high, fsize) values (0,'%s','%s','','director','','%s','','%s',0,'',%d,'2016-12-31',%2.5f,%d,0,0,0,0,'%s','hash','%s',0,0,0,0,'playcommand',0,'','','','','','%s',0,%d,%d,%d,%d,%d)", movietitle,"moviesubtitle","movieplot","movieimdb",movieyear,movieuserrating,movielength ,moviepath.c_str(),coverfile.c_str(),dato.c_str(),0,0,0,0,"");
                    ssqlselect = fmt::format("insert into videometadata(intid , title, subtitle, tagline, director, studio, plot, rating, inetref, collectionref, homepage, year, releasedate, userrating, length, playcount, season, episode,showlevel, filename,hash, coverfile, childid, browse, watched, processed, playcommand, category, trailer, host, screenshot, banner, fanart,insertdate, contenttype, bitrate , width , high, fsize) values (0,'{}','{}','','director','','{}','','{}',0,'',{},'2016-12-31',{:2.5f},{},0,0,0,0,'{}','hash','{}',0,0,0,0,'playcommand',0,'','','','','','{}',0,{},{},{},{},{})",movietitle,"moviesubtitle","movieplot","movieimdb",movieyear,movieuserrating,movielength ,moviepath.c_str(),coverfile.c_str(),dato.c_str(),0,0,0,0,"");
                    recnr++;
                    fprintf(stderr, "Movie db update %2d title %s \n",recnr,movietitle);
                    //mysql_query(conn,"set NAMES 'utf8'");
                    //res = mysql_store_result(conn);
                    mysql_query(conn,ssqlselect.c_str());
                    res = mysql_store_result(conn);
                    if (mysql_error(conn)) {
                      string tmplog;
                      write_logfile(logfile,(char *) "Mysql error.");
                      tmplog="Mysql error :";
                      tmplog=tmplog + mysql_error(conn);
                      write_logfile(logfile,(char *) tmplog.c_str());
                      // printf("%s\n",mysql_error(conn));
                      // exit(0);
                    }
                  }
                }
              } else {
                // not file
              }
            }
          }
        } // end while readdir
      }
    }
    mysql_query(conn,mainsqlselect.c_str());
    res = mysql_store_result(conn);
    if (res) {
      while (((row = mysql_fetch_row(res)) != NULL)) {
        film_oversigt_type new_movie;
        is_db_updated_then_do_clean_up=true;
        // new_movie.resetfilm();
        /* Felt nr from db call
        0 SELECT videometadata.intid 
        1 title
        2 filename
        3 coverfile
        4 length,
        5 year,
        6 rating,
        7 userrating,
        8 plot,
        9 inetref,
        10 videocategory.category,
        11 bitrate,
        12 width,
        13 high,
        14 fsize,
        15 fformat
        16 sub_title
        */
        if (row[0]) new_movie.setfilmid(atoi(row[0]));
        if (row[1]) new_movie.setfilmtitle(row[1]);
        if (row[2]) new_movie.setfilmfilename(row[2]);	                 // fil navn på film
        if (row[3]) new_movie.setfilmcoverfile(row[3]);				           // fil navn på cover fil
        if (row[4]) new_movie.setfilmlength(atoi(row[4]));			         // film længde i unsigned int
        if (row[5]) new_movie.setfilmaar(atoi(row[5]));
        if (row[6]) new_movie.setimdbfilmrating(row[6]);	               // rating hmm imdb ?
        if (row[7]) new_movie.setfilmrating(atoi(row[7]));          		 // user rating
        if (row[8]) new_movie.setfilmsubtitle(row[8]);                   // hent film beskrivelse
        if (row[9]) new_movie.setfilmimdbnummer(row[9]);
        if (row[10]) new_movie.setfilmgenre(row[10]); else new_movie.setfilmgenre((char *) "None");
        if (row[11]) {
          if (strlen(row[11])>0) new_movie.setBitrate(atoi(row[11]));
          if (strlen(row[12])>0) new_movie.setWidth(atoi(row[12]));
          if (strlen(row[13])>0) new_movie.setHigh(atoi(row[13]));
          if (strlen(row[14])>0) new_movie.setSize(atoll(row[14]));
          if (strlen(row[15])>0) new_movie.setFormat(row[15]);
        }
        if (row[16]) new_movie.setfilmsubtitle(row[16]);
        if (row[17]) {
          struct tm tidpunkt;
          strptime((char *) row[17], "%Y-%m-%d %H:%M:%S", &tidpunkt); 
          new_movie.setins_date(&tidpunkt);
        }
        if (strcmp(new_movie.getFormat(),"")==0) {
          if (new_movie.get_media_info_from_file((char *) row[2])) {
            sql_update = fmt::format("update videometadata set length={},bitrate={},width={},high={},fsize={},fformat='{}' where filename like '{}'",new_movie.getfilmlength(),new_movie.getBitrate(), new_movie.getWidth() ,new_movie.getHigh(), new_movie.getSize(), new_movie.getFormat() ,row[2]);
            printf("update movie %s \n",row[1]);
            mysql_query(conn,sql_update.c_str());
            res_update = mysql_store_result(conn);
          }
        }
        filmoversigt.push_back(new_movie);
      }
      // printf("filmoversigt.size() = %d \n",filmoversigt.size());
    }
    // check if movie is deleted in dir
    if (is_db_updated_then_do_clean_up) {
      mainsqlselect = "SELECT videometadata.intid,filename from videometadata";
      conn=mysql_init(NULL);
      if (conn) {
        filhandle=0;
        filhandle=fopen("movie_cleanup_info.log","r+");
        // if file not exist crete first time
        if (filhandle==NULL) filhandle=fopen("movie_cleanup_info.log","w+");
        mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, "mythtvcontroller", 0, NULL, 0);
        mysql_query(conn,"set NAMES 'utf8'");
        res = mysql_store_result(conn);
        mysql_query(conn,mainsqlselect.c_str());
        res = mysql_store_result(conn);
        if (res) {
          while ((res) && ((row = mysql_fetch_row(res)) != NULL))  {
            filepathsize=strlen(configmoviepath)+strlen(row[1])+1+1;            // + NULL + /
            file_to_check_path=new char[filepathsize];
            if (file_to_check_path) {
              strcpy(file_to_check_path,configmoviepath);                       // make path to file
              strcat(file_to_check_path,"/");
              strcat(file_to_check_path,row[1]);
              if (strlen(file_to_check_path)>1) {
                if (!(file_exists(file_to_check_path))) {
                  fputs("Movie deleted filename ",filhandle);
                  fputs(row[1],filhandle);                                      // write to log file
                  fputs("\n",filhandle);
                  delrecid=atol(row[0]);
                  // delete from db
                  // sprintf(sqlselect,"delete from videometadata where intid=%ld limit 1",delrecid);
                  ssqlselect = fmt::format("delete from videometadata where intid={} limit 1",delrecid);
                  mysql_query(conn,ssqlselect.c_str());
                  res = mysql_store_result(conn);
                }
              }
              delete [] file_to_check_path;                                     // clean up
            }
          }
        }
        if (filhandle) fclose(filhandle);
      } else {
        write_logfile(logfile,(char *) "Can not connect to mysql server.");
      }
    }
    if (filmoversigt.size()>0) this->filmoversigt_antal=filmoversigt.size()-1; else this->filmoversigt_antal=0;
    if (conn) mysql_close(conn);
  }
  movie_oversigt_loaded_nr=0;
  return(1);
}



// ****************************************************************************************
//
// overloaded function in .h file
// hent film oversigt
// create if not exist (mythtv/internal)
//
// ****************************************************************************************

int film_oversigt_typem::opdatere_film_oversigt(char *movietitle) {
  const char *dbname = (char *) "mythtvcontroller";
  // char sqlselect[4000];
  std::string sqlselect;
  std::string mainsqlselect1;
  unsigned int i;
  int filmantal=0;
  char database[200];
  bool dbexist=false;
  // mysql vars
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  // mysql stuf
  strcpy(database,dbname);
  mainsqlselect1 = fmt::format("SELECT videometadata.intid,title,filename,coverfile,length,year,rating,userrating,plot,inetref from videometadata where title like '%{}%' order by category,title",movietitle);
  conn=mysql_init(NULL);
  if (conn) {
    filmoversigt.clear();
    filmantal=0;
    filmoversigt_antal=0;
    mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
    mysql_query(conn,"set NAMES 'utf8'");
    res = mysql_store_result(conn);
    // test table exist
    sqlselect = "SHOW TABLES LIKE 'videometadata'";
    mysql_query(conn,sqlselect.c_str());
    res = mysql_store_result(conn);
    if (res) {
      while ((res) && ((row = mysql_fetch_row(res)) != NULL)) {
        dbexist=true;
      }
    } else dbexist=false;
    if (dbexist==false) {
      dbexist=createdb(conn);
    }
    if (dbexist) {
      mysql_query(conn,"set NAMES 'utf8'");
      res = mysql_store_result(conn);
      mysql_query(conn,mainsqlselect1.c_str());
      res = mysql_store_result(conn);
      i=0;
      if (res) {
        while ((res) && (((row = mysql_fetch_row(res)) != NULL) && (i<FILM_OVERSIGT_TYPE_SIZE))) {
          filmantal++;
          film_oversigt_type new_movie;
          new_movie.setfilmid(atoi(row[0]));
          new_movie.setfilmtitle(row[1]);
          // hentcast(&filmoversigt[i],filmoversigt[i].getfilmid());
          // if (filmoversigt.size() > 0) hentgenre(&filmoversigt[i],filmoversigt[i].getfilmid());
          if (row[8]) {							                                 // hent film beskrivelse
            new_movie.setfilmsubtitle(row[8]);
          } else new_movie.setfilmsubtitle((char *) "");
          new_movie.setfilmfilename(row[2]);	                 // fil navn på film
          new_movie.setfilmcoverfile(row[3]);				           // fil navn på cover fil
          new_movie.setfilmlength(atoi(row[4]));			         // film længde i unsigned int
          new_movie.setfilmaar(atoi(row[5]));
          new_movie.setimdbfilmrating(row[6]);	               // rating hmm imdb ?
          new_movie.setfilmrating(atoi(row[7]));          		 // user rating
          new_movie.setfilmimdbnummer(row[9]);
          if (row[10]) {							                              // category (type text)
            strncpy(new_movie.category_name,row[10],127);   // get name from db
          } else strcpy(new_movie.category_name,"");
          filmoversigt.push_back(new_movie);
          i++;
        }
      }
    }
    mysql_close(conn);
  }
  movie_oversigt_loaded_nr=0;
  if (filmantal>0) this->filmoversigt_antal=filmantal; else this->filmoversigt_antal=0;
  return(filmantal);
}


void movie_drawLinesOfTextfont(MFont *font,const std::string& text, float x, float y, float scale,int maxWidth,int maxlines,int color,bool center) {
  std::istringstream stream(text);
  std::string word;
  std::string currentLine;
  std::string formattext;
  float yoffset=0.0f;
  int linecount=0;
  while (stream >> word) {
    // Check if adding the word exceeds the maximum width then print the line
    if (currentLine.length() + word.length() + 1 > maxWidth) {
      if (currentLine.length()>0) {
        if (center) formattext = fmt::format("{:^{}s}",currentLine,maxWidth);
        else formattext = fmt::format("{}",currentLine);
        renderer.AddText(font, x, y+yoffset  ,formattext,1,1,1,1);
        currentLine = word; // Start a new line with the current word
        linecount++;
        yoffset+=18.0f;
      } else {
        currentLine = word; // Start a new line with the current word
      }
    } else {
      if (!currentLine.empty()) {
        currentLine += " "; // Add a space before the next word
      }
      currentLine += word; // Add the word to the current line
    }
    if (linecount>maxlines) break;
  }
    // Print any remaining text in the current line
  if (linecount<=maxlines) {
    if (!currentLine.empty()) {
      if (currentLine.length()>maxWidth) currentLine.resize(maxWidth);
      if (center) formattext = fmt::format("{:^{}s}",currentLine,maxWidth);
      else formattext = fmt::format("^{}",currentLine,maxWidth);
      renderer.AddText(font, x, y+yoffset  ,formattext,1,1,1,1);
      // drawText(font,formattext.c_str(), x, y + yoffset, scale, color);
    }
  }
}




// ****************************************************************************************
//
// mini oversigt
// i start menu
//
// ****************************************************************************************


void film_oversigt_typem::show_minifilm_oversigt(float _mangley,int filmnr) {
  int lfilmoversigt_antal=6;
  int i=0;
  bool cover3d=false;
  char *lastslash;
  float xvgaz=0.0f;
  char temptxt[200];
  unsigned int sofset=0;
  int bonline=8;
  float boffset;
  int ofs;
  static bool movie_oversigt_loaded=false;
  static int movie_oversigt_loaded_done=0;
  char tmpfilename[200];
  int loader_xpos,loader_ypos;
  int winsizx,winsizy;
  int xpos,ypos;
  static int load_rec=0;
  // load dvd covers dynamic one pr frame
  if (filmoversigt.size() > 0) {
    if ((movie_oversigt_loaded==false) && (load_rec<6)) {
      if (load_rec<filmoversigt_antal) {
        strcpy(tmpfilename,this->filmoversigt[load_rec].getfilmcoverfile());
        if ((file_exists(tmpfilename)) && (this->filmoversigt[load_rec].gettextureid()==0)) {
          this->filmoversigt[load_rec].settextureidfile(tmpfilename);
        }
      }
      if (movie_oversigt_loaded_nr==(int) filmoversigt_antal) {
        movie_oversigt_loaded=true;
        movie_oversigt_loaded_done=1;
      } else load_rec++;
    }
    // glTranslatef(0.0f, 0.0f ,0.0f);
    // mask
    winsizx=200;
    winsizy=200;
    xpos=220;
    ypos=200;
    while((i<lfilmoversigt_antal) && (i+sofset<filmoversigtsize)) {
      renderer.AddTextureRect(100+i,_defaultdvdcover, 100.0f+xpos, ypos, 200, 240,1,1,1,1);
      if (((i+sofset)<filmoversigt_antal) && (filmoversigt[i+sofset].gettextureid())) {
        renderer.AddTextureRect(100+i,filmoversigt[i+sofset].gettextureid(),124.0f+xpos, ypos+2, 174, 236,1,1,1,1);
      }
      strcpy(temptxt,filmoversigt[i+sofset].getfilmtitle());        // movie title
      movie_drawLinesOfTextfont(&myfont,temptxt, 124.0f+xpos + 20, ypos+256, 18, 22, 2, 2, true);
      // renderer.AddText(&myfont, 124.0f+xpos + 20, ypos+256,temptxt,1,1,1,1);    
      xpos+=205;
      i++;
    }
    movie_oversigt_loaded_nr=0;
  }
}



// All new versions 2 *****************************************************************************************************************






// ****************************************************************************************
//
// get text width
//
// ****************************************************************************************


float film_getTextWidth(const std::string& text, float scale) {
  float width = 0.0f;
  for (char c : text){
    // Character ch = characters[c];
    // width += ch.advance * scale;  // glyph advance
  }
  return width;
}


// ****************************************************************************************
//
// Draw cover with new icon overlay
//
// ****************************************************************************************


void movie_drawcover(int x, int y, int w, int h, GLuint textureId,int id,Color3 c) {
  renderer.AddTextureRect(id,textureId, x, y, w, h,1,1,1,1);
}


// ****************************************************************************************
//
// Draw stream item
//
// ****************************************************************************************


void film_oversigt_typem::draw_film_search_item(int x, int y,int ii,GLuint normal_icon,GLuint empty_icon, int stream_key_selected) {
  // Baggrund
  std::string temprgtxt;
  std::string gfxfilename;
  GLuint texture;
  Color3 highcolor={0.30f, 0.50f, 0.90f, 1.0f};
  Color3 normalcolor={0.15f, 0.15f, 0.15f, 1.0f};
  // Cover
  gfxfilename = filmoversigt[ii].getfilmcoverfile();
  float fontsize = 1.0f;
  if (gfxfilename.size() > 0) {
    // load texture if not loaded
    if (filmoversigt[ii].gettextureid() == 0) {
      if (file_exists(gfxfilename.c_str())) {
        filmoversigt[ii].settextureid(loadTexture((char *) gfxfilename.c_str()));
      }
    }
  }
  // Titel
  temprgtxt = fmt::format("{:^20}",filmoversigt[ii].getfilmtitle());
  temprgtxt.resize(20);
  if (filmoversigt[ii].gettextureid() ) texture = filmoversigt[ii].gettextureid(); else texture = normal_icon;
  if (ii == selected_icon_in_view-1) {                                                       // if (ii == film_key_selected-1) {
    if (y<search_startY-50) {
      movie_drawcover(x + 18, y + 18, 174, 214, texture ,ii+100,highcolor);
      renderer.AddText(&myfont,x + 20,y + 200 + 50 ,temprgtxt,1,1,1,1);
      // drawText(font12, temprgtxt.c_str(), x + 10, y - 12, fontsize, 2);
    }
  } else {
    if (y<search_startY-50) {
      movie_drawcover(x + 20, y + 20, 170, 210, texture ,ii+100,normalcolor);                                         // if (ii == film_key_selected-1) {
      renderer.AddText(&myfont,x + 20,y + 200 + 50 ,temprgtxt,1,1,1,1);
      // drawText(font12, temprgtxt.c_str(), x + 10, y - 12, fontsize, 0);
    }
  }
}



// ****************************************************************************************
//
// Draw stream item (in use)
//
// ****************************************************************************************

void film_oversigt_typem::draw_film_item(float x,float y,int ii,GLuint normal_icon,GLuint empty_icon,int stream_key_selected,float introProgress) {
  if (ii < 0 || ii >= static_cast<int>(filmoversigt.size()))
    return;
  float progress = std::max(0.0f, std::min(introProgress, 1.0f));
  if (progress <= 0.0f)
    return;
  auto& film = filmoversigt[ii];
  // ---- LOAD COVER ------------------------------------------
  std::string gfxfilename = film.getfilmcoverfile();
  if (film.gettextureid() == 0 && !gfxfilename.empty()) {
    if (file_exists(gfxfilename.c_str())) {
      film.settextureid(loadTexture(const_cast<char*>(gfxfilename.c_str())));
    }
  }
  GLuint background = normal_icon ? normal_icon : empty_icon;
  GLuint texture = film.gettextureid();
  if (texture == 0) texture = background;
  // ---- GLID OP ---------------------------------------------
  float remaining = 1.0f - progress;
  float animatedY = y + 60.0f * remaining * remaining * remaining;
  // ---- ZOOM: 85 % -> ca. 103 % -> 100 % ----------------------
  const float overshoot = 2.6f;
  float u = progress - 1.0f;
  float backEase = 1.0f + (overshoot + 1.0f) * u * u * u + overshoot * u * u;
  float scale = 0.85f + 0.15f * backEase;
  // ---- FADE ------------------------------------------------
  float alpha = std::max(0.0f, std::min(progress / 0.4f, 1.0f));
  alpha = alpha * alpha * (3.0f - 2.0f * alpha);
  bool selected = (ii == selected_icon_in_view - 1);
  // ---- FÆLLES CENTRUM FOR DVD OG COVER ----------------------
  const float baseWidth = 174.0f;
  const float baseHeight = 214.0f;
  float frameX = x + 18.0f;
  float frameY = animatedY + 18.0f;
  float centerX = frameX + baseWidth * 0.5f;
  float centerY = frameY + baseHeight * 0.5f;
  // Alle lag skaleres omkring samme centrum.
  auto drawLayer = [&](GLuint layerTexture,float layerX,float layerY,float layerWidth,float layerHeight) {
    if (ii==film_icon_over-100) {
      renderer.AddTextureRect(ii + 100,layerTexture,centerX + (layerX - centerX) * scale,centerY + (layerY - centerY) * scale,layerWidth * scale,layerHeight * scale,1.0f, 1.0f, 1.0f, 1.0f);
    } else {
      alpha=alpha-0.15f;
      renderer.AddTextureRect(ii + 100,layerTexture,centerX + (layerX - centerX) * scale,centerY + (layerY - centerY) * scale,layerWidth * scale,layerHeight * scale,1.0f, 1.0f, 1.0f, alpha);
    }
  };
  // DVD-baggrund.
  drawLayer(background,frameX,frameY,baseWidth,baseHeight);
  // Filmcover med samme placering og størrelse som før.
  if (texture != background) {
    if (selected) {
      drawLayer(texture,x + 40.0f,animatedY + 20.0f,152.0f,214.0f);
    } else {
      drawLayer(texture,x + 40.0f,animatedY + 20.0f,152.0f,214.0f);
    }
  }
  if (selected) {
    renderer.AddThickLine( x + 20.0f , animatedY + 18.0f, x + 192.0f, animatedY + 18.0f, 3.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    renderer.AddThickLine( x + 192.0f, animatedY + 18.0f, x + 192.0f, animatedY + 230.0f,3.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    renderer.AddThickLine( x + 192.0f, animatedY + 230.0f, x + 20.0f ,animatedY + 230.0f,3.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    renderer.AddThickLine( x + 20.0f , animatedY + 230.0f, x + 20.0f ,animatedY + 18.0f ,3.0f, 0.0f, 0.0f, 1.0f, 1.0f);
  }
  // ---- TITEL -----------------------------------------------
  std::string formatedtext = fmt::format("{:<40}", film.getfilmtitle());
  formatedtext.resize(40);
  // movie_drawLinesOfTextfont(Font *font,const std::string& text, float x, float y, float scale,int maxWidth,int maxlines,int color,bool center)  
  movie_drawLinesOfTextfont(&myfont,formatedtext,x + 18.0f, animatedY + 248.0f, 18.0f, 21, 2, 2, true);
}



// ****************************************************************************************
//
// No anim version
// Draw stream item
//
// ****************************************************************************************

/*
void film_oversigt_typem::draw_stream_item(int x, int y,int ii,GLuint normal_icon,GLuint empty_icon, int stream_key_selected) {
  // Baggrund
  std::string temprgtxt;
  std::string gfxfilename;
  GLuint texture;
  Color3 highcolor={0.30f, 0.50f, 0.90f, 1.0f};
  Color3 normalcolor={0.15f, 0.15f, 0.15f, 1.0f};
  // Cover
  gfxfilename = filmoversigt[ii].getfilmcoverfile();
  float fontsize = 1.0f;
  if (gfxfilename.size() > 0) {
    // load texture if not loaded
    if (filmoversigt[ii].gettextureid() == 0) {
      if (file_exists(gfxfilename.c_str())) {
        filmoversigt[ii].settextureid(loadTexture((char *) gfxfilename.c_str()));
      }
    }
  }
  // Titel
  temprgtxt = fmt::format("{:^20}",filmoversigt[ii].getfilmtitle());
  temprgtxt.resize(20);
  if (filmoversigt[ii].gettextureid() ) texture = filmoversigt[ii].gettextureid(); else texture = normal_icon;
  if (ii == selected_icon_in_view-1) {
    movie_drawcover(x + 18, y + 18, 174, 214, normal_icon ,ii+100,highcolor);
    if (texture!=normal_icon) movie_drawcover(x + 18 + 20, y + 18, 174 - 20, 214, texture ,ii+100,highcolor);
    renderer.AddText(&myfont,x + 20,y + 200 + 50 ,temprgtxt,1,1,1,1);
    // movie_drawLinesOfTextfont(&myfont,temprgtxt,x + 18.0f, animatedY + 248.0f, 18.0f, 21, 2, 2, true);    
  } else {
    movie_drawcover(x + 18, y + 18, 174, 214, normal_icon ,ii+100,highcolor);
    if (texture!=normal_icon) movie_drawcover(x + 20 + 20 , y + 20, 170 - 20, 210, texture ,ii+100,normalcolor);
    renderer.AddText(&myfont,x + 20,y + 200 + 50 ,temprgtxt,1,1,1,1);
    // movie_drawLinesOfTextfont(&myfont,temprgtxt,x + 18.0f, animatedY + 248.0f, 18.0f, 21, 2, 2, true);    
  }
}

*/

// **************************************************************************************************
//
// Film oversigt with kinetic scroll
//
// **************************************************************************************************

void film_oversigt_typem::show_film_search_oversigt(float _mangley,int filmnr) {
  static bool cursor;
  float yof_top=orgwinsizey-150;                               // start ypos
  float xof_top=((orgwinsizex-itemWidth)/2)-(1200/2);
  // ---- KINETIC SCROLL ---------------------------------------
  scrollVel *= friction;
  scrollPos += scrollVel;
  if (fabs(scrollVel) < 0.01f) scrollVel = 0;
  int totalRows   = (int)ceil((float)filmoversigt.size() / itemsPerRow);
  int visibleRows = viewHeight / rowHeight;
  float maxScroll = std::max(0.0f, (float)(totalRows - visibleRows) * rowHeight);
  // scrollPos = std::clamp(scrollPos, 0.0f, maxScroll);
  if (scrollPos < 0) {
      scrollPos = 0;
      scrollVel = 0;
  } else if (scrollPos > maxScroll) {
      scrollPos = maxScroll;
      scrollVel = 0;
  }
  // ---- CALC --------------------------------------------------
  int firstRow   = (int)(scrollPos / rowHeight);
  float subOff   = fmod(scrollPos, rowHeight);
  int sofset     = (firstRow * itemsPerRow);
  int screenTop = startY+75;
  int xof = startX;
  int visibleItems = (visibleRows + 3) * itemsPerRow;
  // show search box
  glEnable(GL_TEXTURE_2D);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glBindTexture(GL_TEXTURE_2D,big_search_bar);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glLoadName(0);
  glBegin(GL_QUADS); 
  glTexCoord2f(0, 0); glVertex3f( xof_top+10, yof_top+10, 0.0);
  glTexCoord2f(0, 1); glVertex3f( xof_top+10,yof_top+(rowHeight/2)-20, 0.0);
  glTexCoord2f(1, 1); glVertex3f( xof_top+1200-10, yof_top+(rowHeight/2)-20 , 0.0);
  glTexCoord2f(1, 0); glVertex3f( xof_top+1200-10, yof_top+10 , 0.0);
  glEnd();
  /*
  // old ver
  // ---- RENDER -----------------------------------------------
  // show seach string
  if (strcmp(keybuffer,"")!=0) {
    // drawText(font24, keybuffer, 300.0f, 980.0f, 1.0f, 0);
    float textWidth = film_getTextWidth(keybuffer, 1.0f);
    // if (cursor) drawText(font24, "_", 300.0f+textWidth, 980.0f, 1.0f, 0);
  }
  for (int i = 0; i < visibleItems && (sofset + i) < filmoversigt.size(); ++i) {
    int index = sofset + i;
    int col = i % itemsPerRow;
    int row = i / itemsPerRow;
    int x = xof + col * itemWidth + 40;
    int y = screenTop - (row * rowHeight) + subOff - 40;
    if (index>7) { 
      draw_film_search_item( x, y, index-8, _defaultdvdcover, _defaultdvdcover, film_select_iconnr );
    }
  }
  */

  // ---- RENDER -----------------------------------------------
  for (int i = 0; i < visibleItems && (sofset+i) < filmoversigt.size();i++) {
    int index = sofset + i;
    int col = i % itemsPerRow;
    int row = i / itemsPerRow;
    int x = startX + col * itemWidth + 20;
    int y = startY + row * rowHeight - subOff - 20;
    draw_film_search_item( x, y, index, _defaultdvdcover, _defaultdvdcover, film_select_iconnr );
  }
}



// **************************************************************************************************
//
// Film oversigt with kinetic scroll
//
// **************************************************************************************************



void film_oversigt_typem::show_film_oversigt(float _mangley,int filmnr) {
  if (itemsPerRow <= 0 || rowHeight <= 0 || viewHeight <= 0)
    return;
  if (filmoversigt.empty()) {
    filmIntroStarted = false;
    filmIntroFinished = false;
    scrollPos = 0.0f;
    scrollVel = 0.0f;
    return;
  }
  // ---- KINETIC SCROLL ---------------------------------------
  scrollVel *= friction;
  scrollPos += scrollVel;
  if (std::fabs(scrollVel) < 0.01f)
    scrollVel = 0.0f;
  int count = static_cast<int>(filmoversigt.size());
  int totalRows = (count + itemsPerRow - 1) / itemsPerRow;
  float maxScroll = std::max(
    0.0f,
    totalRows * static_cast<float>(rowHeight) -
    static_cast<float>(viewHeight)
  );
  if (scrollPos < 0.0f) {
    scrollPos = 0.0f;
    scrollVel = 0.0f;
  } else if (scrollPos > maxScroll) {
    scrollPos = maxScroll;
    scrollVel = 0.0f;
  }
  // ---- GRID ------------------------------------------------
  int firstRow = static_cast<int>(scrollPos / rowHeight);
  int sofset = firstRow * itemsPerRow;
  float subOff = std::fmod(
    scrollPos,
    static_cast<float>(rowHeight)
  );
  int visibleRows = static_cast<int>(std::ceil((static_cast<float>(viewHeight) + subOff) / static_cast<float>(rowHeight)));
  int visibleItems = std::min((visibleRows + 3) * itemsPerRow,count - sofset);
  int introCount = std::min(visibleRows * itemsPerRow,count - sofset);
  if (introCount <= 0)
    return;
  int introRows = (introCount + itemsPerRow - 1) / itemsPerRow;
  int introCols = std::min(itemsPerRow, introCount);
  // ---- FÆLLES INTROTID --------------------------------------
  const auto now = std::chrono::steady_clock::now();
  if (!filmIntroStarted) {
    filmIntroStart = now;
    filmIntroScrollStart = scrollPos;

    filmIntroStarted = true;
    filmIntroFinished = false;
  }
  float elapsed = std::chrono::duration<float>(
    now - filmIntroStart
  ).count();
  const float duration = 0.65f;
  int maxWaveStep = (introRows - 1) + (introCols - 1);
  float waveDelay = maxWaveStep > 0 ? std::min(0.05f, 0.35f / maxWaveStep) : 0.0f;
  float introEnd = duration + maxWaveStep * waveDelay;
  // Scrolling afslutter introen.
  if (elapsed >= introEnd || std::fabs(scrollPos - filmIntroScrollStart) > 0.5f) {
    filmIntroFinished = true;
  }

  // ---- TEGN FILM -------------------------------------------
  for (int i = 0; i < visibleItems; ++i) {
    int index = sofset + i;
    int col = i % itemsPerRow;
    int row = i / itemsPerRow;
    float x = startX + col * itemWidth;
    float y = startY + row * rowHeight - subOff - 20.0f;
    float progress = 1.0f;
    if (!filmIntroFinished) {
      // Bufferrækker venter på introens afslutning.
      if (i >= introCount)
        continue;
      // Nederste højre først, øverste venstre sidst.
      int waveStep = (introRows - 1 - row) + (introCols - 1 - col);
      float delay = waveStep * waveDelay;
      progress = std::max(0.0f, std::min((elapsed - delay) / duration, 1.0f));
    }
    draw_film_item(x,y,index,_defaultdvdcover,_defaultdvdcover,film_select_iconnr,progress);
  }
}



// **********************************************************************************
//
// old version
//
// **********************************************************************************

void film_oversigt_typem::show_film_oversigt1(float _mangley,int filmnr) {
  // ---- KINETIC SCROLL ---------------------------------------
  scrollVel *= friction;
  scrollPos += scrollVel;
  if (fabs(scrollVel) < 0.01f) scrollVel = 0;
  int totalRows   = (int)ceil((float)filmoversigt.size() / itemsPerRow);
  int visibleRows = viewHeight / rowHeight;
  float maxScroll = std::max(0.0f, (float)(totalRows - visibleRows) * rowHeight);
  // scrollPos = std::clamp(scrollPos, 0.0f, maxScroll);
  if (scrollPos < 0) {
      scrollPos = 0;
      scrollVel = 0;
  }
  else if (scrollPos > maxScroll) {
      scrollPos = maxScroll;
      scrollVel = 0;
  }
  // ---- CALC --------------------------------------------------
  int firstRow   = (int)(scrollPos / rowHeight);
  float subOff   = fmod(scrollPos, rowHeight);
  int sofset     = firstRow * itemsPerRow;
  int screenTop = startY;
  int xof = startX;
  int visibleItems = (visibleRows + 3) * itemsPerRow;
  for (int i = 0; i < visibleItems && (sofset+i) < filmoversigt.size();i++) {
    int index = sofset + i;
    int col = i % itemsPerRow;
    int row = i / itemsPerRow;
    int x = startX + col * itemWidth + 10;
    int y = startY + row * rowHeight - subOff - 20;
    draw_film_item( x, y, index, _defaultdvdcover, _defaultdvdcover, film_select_iconnr );
  }
}





