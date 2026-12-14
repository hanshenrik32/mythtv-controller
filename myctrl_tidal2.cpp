//
// All tidal functions
//
#include <GL/glew.h>
#include <stdio.h>
#include <stdlib.h>

#include <string.h>
#include <mysql.h>
#include <pthread.h>                    // multi thread support
#include <libxml/parser.h>              // xml parser
#include <sys/stat.h>
#include <time.h>
#include <curl/curl.h>                  // lib curl
#include <unistd.h>
#include <stdlib.h>
#include <string>
#include <algorithm>
#include <string.h>
#include <dirent.h>
#include <filesystem>                   // File system access.
#include <fstream>
#include <iostream>
#include <vector>
#include <fmt/format.h>
#include <unistd.h>
#include <experimental/filesystem>
#include <spawn.h>
#include <string>
#include <unistd.h>
#include <spawn.h>
#include <unistd.h>
#include <sys/wait.h>
#include <cerrno>
#include <cstring>
#include <sys/types.h>
#include <sys/stat.h>
#include <cstdio>
#include <cstdlib>



// sound system include fmod

#include "/opt/mythtv-controller/fmodstudioapi20400linux/api/core/inc/fmod.hpp"
#include "/opt/mythtv-controller/fmodstudioapi20400linux/api/core/inc/fmod_errors.h"

// # show all playlist from tidal even if they only have 1 song. Default is to hide playlist with only 1 song. Set to true to show all playlist.
bool tidal_all_type_of_playes = false;

#include "renderer.h"
// json parser
#include "json-parser/json.h"
// global def
#include "myth_setup.h"
// web server stuf used to get token
#include "mongoose-master/mongoose.h"
#include "utility.h"
#include "myth_ttffont.h"
#include "utility.h"
// jpg/png file reader
#include "readjpg.h"
#include "loadpng.h"
// web file loader
#include "myctrl_readwebfile.h"
#include "myctrl_tidal2.h"
// #include "myctrl_glprint.h"
#include "myth_config.h"

// extern mFont font12;  // 12px font
// extern mFont font18;  // 18px font
// extern mFont font24;  // 24px font

extern MFont myfont;
extern MFont myfont2;
extern MFont myfont_search_bar;

extern int setup_icon_over;

extern GLuint playing_tidal_icon_texture;
extern GLuint onlineradio_empty;
extern int do_show_tidal_search_oversigt;
// extern Character characters[];
extern config_icons config_menu;
extern unsigned int do_show_editor_select_linie;
extern GLuint _textureupdatetidalview; 	        // update icon tidal playlist in editor
const char *tidal_gfx_path = "tidal_stuf/tidal_gfx/";
const int tidal_pathlength=80;
const int tidal_namelength=80;
const int tidal_desclength=2000;
const int feed_url=2000;
//bool tidal_debug_json=false;
extern FILE *logfile;
extern char localuserhomedir[4096];                                                         // get in main
extern int debugmode;
extern tidal_class tidal_oversigt;
extern char *dbname;                                           // internal database name in mysql (music,movie,radio)
extern char configmysqluser[256];                              //
extern char configmysqlpass[256];                              //
extern char configmysqlhost[256];                              //
extern char configmusicpath[256];

extern int orgwinsizey,orgwinsizex;
extern float configdefaulttidalfontsize;

extern GLuint spotify_icon_border;                 // spotify border icon for spotify icon
extern GLuint _texturemovieinfobox;
extern GLuint mobileplayer_icon;                   // mobile player icon
extern GLuint pcplayer_icon;                       // pc player icon
extern GLuint unknownplayer_icon;
extern int tema;
extern GLuint normal_icon;
extern GLuint _textureIdback;
extern GLuint newstuf_icon;
extern GLuint empty_icon;

extern GLuint big_search_bar_playlist;                    // big search bar used by sporify search
extern GLuint big_search_bar_track;                    // big search bar used by sporify search
extern GLuint big_search_bar_albumm;                    // big search bar used by sporify search
extern GLuint big_search_bar_artist;                    // big search bar used by sporify search
extern GLuint tidal_big_search_bar_artist;
extern GLuint tidal_big_search_bar_album;
extern GLuint tidal_big_search_bar_track;
extern GLuint setuprssback;
extern GLuint setuptidalback;
extern GLuint _textureclose;
extern GLuint setupkeysbar1;

extern GLuint setupscreenback;

extern float configsoundvolume;                           // default sound volume

extern unsigned int do_show_setup_select_linie;

extern FMOD::System    *sndsystem;
extern FMOD::Sound     *sound;
extern FMOD::Channel   *channel;
extern int fmodbuffersize;
extern bool do_sqlite;

extern char keybuffer[512];                     // keyboard buffer
extern std::string keybuffer1;

// used by json passer

bool tidal_process_track=false;
bool tidal_process_playlist=false;
bool tidal_process_songs=false;
bool tidal_process_href=false;
bool tidal_process_description=false;
bool tidal_process_image=false;
bool tidal_process_name=false;
bool tidal_process_items=false;
bool tidal_process_track_nr=false;
bool tidal_process_release_date=false;
bool tidal_process_url=false;
bool tidal_process_id=false;
bool tidal_process_type=false;
bool tidal_process_title=false;
bool tidal_process_duration=false;
bool tidal_process_numberOfItems=false;
bool tidal_process_popularity=false;

bool tidal_process_a_name=false;


// used by playlist json passer

bool tidal_process_resource=false;
bool tidal_process_attributes=false;

bool tidal_process_imagecover=false;
bool tidal_process_releasedate=false;
bool tidal_process_artist=false;
bool tidal_process_numberOfTracks=false;

static int antalplaylists_temp=0;

namespace fs = std::filesystem;

//
// tidal defines for urls
//

static const char *TIDAL_TOKEN_URL = "https://auth.tidal.com/v1/oauth2/token";
static const char *TIDAL_ARTIST_URL = "https://openapi.tidal.com/v2/artists/";
static const char *TIDAL_USER_COLLECTIONS_URL = "https://openapi.tidal.com/v2/userCollections/";
static const char *TIDAL_ALBUM_URL = "https://openapi.tidal.com/v2/albums/";
static const char *TIDAL_ME_URL = "https://api.tidal.com/v1/me";
static const char *TIDAL_SEARCHRESULTS_URL = "https://openapi.tidal.com/v2/searchResults/";
// func that use it do not work for now.
static const char *TIDAL_ME_PLAYLISTS_ITEMS_URL = "https://openapi.tidal.com/v2/playlists/me?include=items";

// Web port
static const char *s_http_port = "8100";
static struct mg_serve_http_opts s_http_server_opts;

extern Renderer renderer;

// ****************************************************************************************
//
// glprint text
//
// ****************************************************************************************

void myglprint6(char *string) {
  int len,i;
  len = (int) strlen(string);
  for (i = 0; i < len; i++) glutBitmapCharacter(GLUT_BITMAP_9_BY_15, string[i]);
}

void myglprint18_1(char *string) {
  int len,i;
  len = (int) strlen(string);
  for (i = 0; i < len; i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, string[i]);
}




size_t tidal_curl_writeFunction(void *ptr, size_t size, size_t nmemb, std::string* data) {
    data->append((char*) ptr, size * nmemb);
    return size * nmemb;
}

static size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
  size_t written = fwrite(ptr, size, nmemb, (FILE *)stream);
  return written;
}


// ****************************************************************************************
// file writer
// ****************************************************************************************

static size_t tidal_file_write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
  size_t written = fwrite(ptr, size, nmemb, (FILE *)stream);
  return written;
}

// ****************************************************************************************
//
// process types in file for process playlist files (songs)
//
// ****************************************************************************************

bool process_token_token1;
bool process_token_token2;

void tidal_class::process_object_token(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.object.length;
  for (x = 0; x < length; x++) {
    //print_depth_shift(depth);
    //printf("x=%d depth=%d object[%d].name = %s  \n",x,depth, x, value->u.object.values[x].name);
    if (strcmp(value->u.object.values[x].name,"token1")==0) {
      process_token_token1=true;
    }
    if (strcmp(value->u.object.values[x].name , "token2" )==0) {
      process_token_token2=true;
    }
    process_value_token(value->u.object.values[x].value, depth+1,x);
  }
}

// *****************************************************************************************
//
// internal function to process json data
//
// ****************************************************************************************

void tidal_class::process_array_token(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.array.length;
  //printf("array found\n");
  for (x = 0; x < length; x++) {
    process_value_token(value->u.array.values[x], depth,x);
  }
}


// ****************************************************************************************
// xml parse tokendata
//
// IN USE
//
// ****************************************************************************************

void tidal_class::process_value_token(json_value* value, int depth,int x) {
  int j;
  if (value == NULL) return;
  if (value->type != json_object) {
    //print_depth_shift(depth);
  }
  switch (value->type) {
    case json_none:
      //if (tidal_debug_json) fprintf(stdout,"none\n");
      break;
    case json_object:
      process_object_token(value, depth+1);
      break;
    case json_array:
      process_array_token(value, depth+1);
      break;
    case json_integer:
      // printf("int: %10" PRId64 "\n", value->u.integer);
      break;
    case json_double:
      // fprintf(stdout,"double: %f\n", value->u.dbl);
      break;
    case json_string:
      // printf("Value found = %s x = %d deepth = %d \n ",value->u.string.ptr,x,depth);
      if (process_token_token1) {
        process_token_token1=false;
      }
      if (process_token_token2) {
        process_token_token2=false;
      }
      break;
    case json_boolean:
      //if (tidal_debug_json) fprintf(stdout,"bool: %d\n", value->u.boolean);
      break;
  }
}



static int s_exit_flag = 0;


// ****************************************************************************************
//
// Constructor tidal devices
//
// ****************************************************************************************

tidal_device_def::tidal_device_def() {
  strcpy(id,"");
  is_active=false;
  is_private_session=false;
  is_restricted=false;
  strcpy(name,"");
  strcpy(devtype,"");
  devvolume=0;
}

// ****************************************************************************************
//
// Constructor tidal active player
//
// ****************************************************************************************


tidal_active_play_info_type::tidal_active_play_info_type() {
  progress_ms=0;
  duration_ms=0;
  cover_image=0;
  popularity=0;
  is_playing=false;
};

// ****************************************************************************************
//
// Constructor tidal oversigt type
//
// ****************************************************************************************

tidal_oversigt_type::tidal_oversigt_type() {
  feed_showtxt="";
  feed_name="";
  feed_desc="";
  feed_gfx_url="";
  feed_release_date="";
  playlistid="";
  playlisturl="";
  feed_group_antal=0;
  feed_path_antal=0;
  nyt=false;
  textureId=0;
  type=0;                                 // 0 = playlist / 1 = songs / 2 = search artist / 3 = artist records/albums
  intnr=0;
};



// ****************************************************************************************
//
// used by icon anim
//
// ****************************************************************************************

bool tidal_class::reset_amin_in_viewer() {
  //printf("************** RESET ANIM ************************************* \n ");
  anim_viewer=true;
  anim_viewer_search=true;
  anim_angle=180.0f;
  return(true);
}



// ****************************************************************************************
//
// Constructor
//
// ****************************************************************************************

tidal_class::tidal_class() : antal(0) {
  int port_cnt, n;
  int err = 0;
  anim_angle = 180.0f;
  anim_viewer = true;
  stream_optionselect = 0;							                                        // selected line in stream options
  tidal_oversigt_loaded = false;
  tidal_oversigt_loaded_nr = 0;
  antal = 0;
  antal_search = 0;
  antalplaylists_search = 0;
  type = 0;
  searchtype = 1;
  search_loaded = false;                                                        // load icobn gfx afload search is loaded done by thread.
  tidal_aktiv_song_antal = 0;                                                   //
  gfx_loaded = false;			                                                      // gfx loaded default false
  tidal_is_playing = false;                                                     // is we playing any media
  tidal_is_pause = false;                                                       // is player on pause
  show_search_result = false;                                                   // are we showing search result in view
  antalplaylists = 0;                                                           // antal playlists
  loaded_antal = 0;                                                             // antal loaded
  search_playlist_song = 0;
  texture_loaded = false;
  tidal_aktiv_song_nr = 0;
  tidal_playingnr = -1;
  // printf("Starting tidal web server on port %s \n",s_http_port);
  // start web server
  // create web server not needed to get token for tidal
  /*
  mg_mgr_init(&mgr, NULL);                                                  // Initialize event manager object
  c = mg_bind(&mgr, s_http_port, ev_handler);                               // setup http req handler
  mg_set_protocol_http_websocket(c);                                        //
  */
  active_tidal_device = -1;                                                   // active tidal device -1 = no dev is active
  active_default_play_device = active_tidal_device;                           //
  aktiv_song_tidal_icon = 0;                                                  //
  tidal_client_id="client_id";
  tidal_secret_id="secret_id";
  strcpy(tidaltoken,"");                                                    //
  strcpy(tidaltoken_refresh,"");                                            //
  // strcpy(tidal_client_id,"client_id");
  // strcpy(tidal_secret_id,"secret_id");
  strcpy(active_default_play_device_name,"");
  strcpy(overview_show_band_name,"");                                         //
  strcpy(overview_show_cd_name,"");                                           //
  tidal_device_antal = 0;
  tidal_update_loaded_begin = false;                                          // true then we are update the stack data
  loading_search_string="";
}



// ****************************************************************************************
//
// Destructor
//
// ****************************************************************************************

tidal_class::~tidal_class() {
  // mg_mgr_free(&mgr);                                             // delete web server again
  // mg_mgr_free(&client_mgr);                                      // delete web client
  clean_tidal_oversigt();                                          // clean tidal class
}






// ****************************************************************************************
//
// Set texture loaded flag
//
// ****************************************************************************************

void tidal_class::set_textureloaded(bool set) {
  texture_loaded=set; 
}


// ****************************************************************************************
//
// Get album by artist NOT IN USE
//
// ****************************************************************************************


int Get_albums_by_artist() {
  std::string curlstring="curl -X 'GET' \
  'https://openapi.tidal.com/artists/1566/albums?countryCode=US&offset=0&limit=50' \
  -H 'Authorization: Bearer eyJraWQiOiJ2OU1GbFhqWSIsImFsZyI6IkVTMjU2In0.eyJ0eXBlIjoibzJfYWNjZXNzIiwic2NvcGUiOiIiLCJnVmVyIjowLCJzVmVyIjowLCJjaWQiOjEwNjA2LCJleHAiOjE3MDI1MDMzMzksImlzcyI6Imh0dHBzOi8vYXV0aC50aWRhbC5jb20vdjEifQ._nwyfiDuTO-MdHIlyzflhHklh6o-as0wlgWnoeVEumU8opSrSakLLfrKH_X-VNBE0SN31jRmbk_XdViuu-dBOQ' \
  -H 'Content-Type: application/vnd.tidal.v1+json'";
  system(curlstring.c_str());
  return(1);
}






// ****************************************************************************************
//
// Funktion to draw lines of text in screen.
//
// ****************************************************************************************

void drawLinesOfTextfont(MFont *font,const std::string& text, float x, float y, float scale,int maxWidth,int maxlines,int color,bool center) {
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






// *******************************************************************************************
// 
// save playlist in db
//
// *******************************************************************************************

int tidal_class::save_tidal_oversigt_playlists(char *playlistfilename,int tidalknapnr) {
  const char *database = (char *) "mythtvcontroller";
  bool fault;
  std::string sql_insert;
  std::string sql_search;
  std::string playlistid;
  bool fundet;
  std::string temptxt;
  unsigned int i;
  // mysql vars
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;  
  // write_logfile(logfile,(char *) "Tidal start playlist save.");
  i=0;
  conn=mysql_init(NULL);
  // Connect to database
  mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
  mysql_query(conn,"set NAMES 'utf8'");
  playlistid=stack[tidalknapnr].playlistid;
  res = mysql_store_result(conn);
  if (conn) {
    // First inset into playlist db
    sql_insert = "insert IGNORE into mythtvcontroller.tidalcontentplaylist (playlistname,paththumb,playlistid,release_date,artistid,play_count, lastplayed, nr_of_songs, id) values ('";
    sql_insert = sql_insert + fmt::format("{:s}",stack_search[tidalknapnr].feed_showtxt);                            // playlist name
    sql_insert = sql_insert + "','";
    sql_insert = sql_insert + fmt::format("{:s}",stack_search[tidalknapnr].feed_gfx_url);                                  // cover
    sql_insert = sql_insert + "','";
    sql_insert = sql_insert + fmt::format("{:s}",stack_search[tidalknapnr].playlistid);                                    // playlist id 0
    sql_insert = sql_insert + "',";
    sql_insert = sql_insert + "now()";                                                                             // dato
    sql_insert = sql_insert + ",'";
    sql_insert = sql_insert + fmt::format("{:s}",stack_search[tidalknapnr].feed_artist);                                  // artist name
    sql_insert = sql_insert + "',1,";
    sql_insert = sql_insert + "now(),";
    printf("name %s NR OF SONGS IN PLAYLIST = %d \n",stack_search[tidalknapnr-1].feed_showtxt.c_str(),stack_search[tidalknapnr-1].numberOfTracks);
    sql_insert = sql_insert + fmt::format("{}",stack_search[tidalknapnr].numberOfTracks);    // nr of songs in playlist
    sql_insert = sql_insert + ",0)";

    printf("sql = %s \n",sql_insert.c_str());
    mysql_query(conn,sql_insert.c_str());    
    res = mysql_store_result(conn);

    // get id
    sql_search = "select playlistid from mythtvcontroller.tidalcontentplaylist where playlistname like '";
    sql_search = sql_search + playlistfilename;
    sql_search = sql_search + "'";
    mysql_query(conn,sql_search.c_str());
    res = mysql_store_result(conn);
    fundet=false;
    if (res) {
      while ((row = mysql_fetch_row(res)) != NULL) {
        // playlistid = row[0];
        fundet = true;
      }
    }
    if (fundet) {
      // Now update/create files in db.
      i=0;
      while(i<tidal_aktiv_song_antal) {
        temptxt=fmt::format("insert IGNORE into mythtvcontroller.tidalcontent (name,paththumb,playpath,playlistid,play_count,id) values ('{}','{}','{}','{}',0,0) ON DUPLICATE KEY UPDATE playpath='{}'",(char *) tidal_aktiv_song[i].song_name.c_str(),(char *) tidal_aktiv_song[i].cover_image_url.c_str(),(char *) tidal_aktiv_song[i].playurl.c_str(),playlistid,(char *) tidal_aktiv_song[i].playurl.c_str() );
        mysql_query(conn,temptxt.c_str());
        res = mysql_store_result(conn);
        if (res) fault=false;
        i++;
      }
    }
    mysql_close(conn);
    write_logfile(logfile,(char *) "Tidal playlist save done.");
  } else {
    write_logfile(logfile,(char *) "Tidal playlist save error. No access to mariadb.");
  }
  return(!(fault));
}



// ****************************************************************************************
//
// json parser
// private
//
// ****************************************************************************************

static void print_depth_shift(int depth)
{
  int j;
  for (j=0; j < depth; j++) {
    printf(" ");
  }
}

std::string tidal_playlist_id="";
std::string tidal_playlist_title="";
long tidal_playlist_numberOfItems=0;
std::string tidal_playlist_releasedate="";
tidal_oversigt_type cnew_tidal_record;
static std::string tidal_playlist_artist="";
static std::string gfxurl="";

// ****************************************************************************************
//
// json parser
// private
//
// ****************************************************************************************


void tidal_class::process_object(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.object.length;
  for (x = 0; x < length; x++) {
    // artist name
    if (strcmp(value->u.object.values[x].name , "name" )==0) {
      tidal_process_artist=true;
    }
    // playlist id
    if (strcmp(value->u.object.values[x].name , "id" )==0) {
      tidal_process_id=true;
    }
    // playlist name
    if (strcmp(value->u.object.values[x].name , "title" )==0) {
      tidal_process_title=true;
    }
    // nr of songs in playlist
    if (strcmp(value->u.object.values[x].name , "numberOfItems" )==0) {
      tidal_process_numberOfItems=true;
    }
    // release date
    if (strcmp(value->u.object.values[x].name , "releaseDate" )==0) {
      tidal_process_releasedate=true;
    }
    // save rec
    if (strcmp(value->u.object.values[x].name , "popularity" )==0) {
      tidal_process_popularity=true;
    }
    if (strcmp(value->u.object.values[x].name , "type" )==0) {
      tidal_process_type=true;
    }
    // print_depth_shift(depth);
    // printf("x = %2d depth+1 = %2d    object[%d].name = %s\n",x, depth+1, x, value->u.object.values[x].name);
    process_value(value->u.object.values[x].value, depth+1);
  }
}


// ****************************************************************************************
//
// json process array
// private
//
// ****************************************************************************************


void tidal_class::process_array(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.array.length;
  // printf("array\n");
  for (x = 0; x < length; x++) {
    process_value(value->u.array.values[x], depth);
  }
}


// ****************************************************************************************
//
// process json value (artist play list files)
// private func function json parser
//
// ****************************************************************************************


void tidal_class::process_value(json_value* value, int depth) {
  std::string downloadfilenamelong="";
  if (value == NULL) {
    return;
  }

  if (stopSearch.load()) {
    printf("Stop search\n");
    return;
  }

  if (value->type != json_object) {
    // print_depth_shift(depth);
  }
  switch (value->type) {
    case json_none:
      printf("none\n");
      break;
    case json_null:
      printf("null\n");
      break;
    case json_object:
      process_object(value, depth+1);
      break;
    case json_array:
      process_array(value, depth+1);
      break;
    case json_integer:
      // printf("int: %10ld\n", (long)value->u.integer);
      // #3
      if (tidal_process_numberOfItems) {
        if (depth==7) {
          tidal_playlist_numberOfItems=value->u.integer;
          // printf("Playlist numberOfItems found: %d\n", (long)value->u.integer);
        }
      }
      break;
    case json_double:
      // printf("double: %f\n", value->u.dbl);
      break;
    case json_string:
      // printf("depth %d string: %s\n",depth , value->u.string.ptr);
      // #0      
      if (tidal_process_artist) {
        tidal_process_artist=false;
        if (depth==6) {
          printf("\nArtist found: %s\n", value->u.string.ptr);          
          tidal_playlist_artist=value->u.string.ptr;
        }
      }
      // #1
      if (tidal_process_id) {
        tidal_process_id=false;
        if (depth==5) {
          // printf("Playlist id found: %s\n", value->u.string.ptr);
          tidal_playlist_id=value->u.string.ptr;
        }
      }
      // #2
      if (tidal_process_title) {
        tidal_process_title=false;
        if (depth==7) {
          // printf("Playlist title found: %s\n", value->u.string.ptr);
          tidal_playlist_title=value->u.string.ptr;
        }
      }
      // #4
      if (tidal_process_releasedate)  {
        tidal_process_releasedate=false;
        if (depth==7) {
          // printf("Playlist releaseDate found: %s\n", value->u.string.ptr);
          tidal_playlist_releasedate=value->u.string.ptr;
        }
      }
      // #5
      if (tidal_process_popularity) {
        // create new record from data collected from json file
        // printf("popularity found : %s\n", value->u.string.ptr);
        if  (depth==7) {
          if (playlist_type=="albums") {
            // printf("playlist_type=%s Save record \n\n ",playlist_type.c_str());
            cnew_tidal_record.feed_artist=tidal_playlist_artist;
            cnew_tidal_record.playlistid=tidal_playlist_id;
            cnew_tidal_record.feed_showtxt=tidal_playlist_title;
            cnew_tidal_record.feed_name=tidal_playlist_title;
            cnew_tidal_record.feed_release_date=tidal_playlist_releasedate;
            cnew_tidal_record.numberOfTracks=tidal_playlist_numberOfItems;
            // strcpy(cnew_tidal_record.type_of_media,"ALBUM");
            cnew_tidal_record.type_of_media = "ALBUM";
            // get url for artist cover image
            gfxurl=get_artist_cover_image((char *) tidal_playlist_id.c_str());
            cnew_tidal_record.feed_gfx_url=gfxurl;
            downloadfilenamelong = localuserhomedir;
            downloadfilenamelong = downloadfilenamelong + "/tidal_stuf/tidal_gfx/";
            downloadfilenamelong = downloadfilenamelong + tidal_playlist_id;
            downloadfilenamelong = downloadfilenamelong + ".jpg";
            cnew_tidal_record.feed_gfx_url=downloadfilenamelong;
            // if dir do not exist create it
            std::string dirtocreate = localuserhomedir;
            dirtocreate = dirtocreate + "/tidal_stuf/tidal_gfx";
            if (!(fs::exists(dirtocreate))) {
              if  (!(fs::create_directories(dirtocreate))) {
                printf("Error create dir %s \n",dirtocreate.c_str());
                write_logfile(logfile,(char *) "Error create dir for tidal gfx. (homedir/tidal_gfx)");
              }
            }
            if (!(file_exists(downloadfilenamelong.c_str()))) {
              // download image
              tidal_download_image((char *) gfxurl.c_str(),(char *) downloadfilenamelong.c_str());
            }
            stack.push_back(cnew_tidal_record);            
            stack_search.push_back(cnew_tidal_record);
            antalplaylists++;
            antal++;
            // printf("Tidal add album : %s\n",cnew_tidal_record.feed_showtxt.c_str());
            printf(".");
            std::cout.flush();
          }
        }
        if (depth==9) {
        }
        tidal_process_popularity=false;
      }
      if (tidal_process_type) {
        if (depth==5) {
          // art of playlist album / single
          playlist_type=value->u.string.ptr;
        }
        if (depth==7) {
        }
        tidal_process_type=false;
      }
      break;
    case json_boolean:
      break;
  }
}




// ***************************************************************************************************************************
//
// json
// process users playlist
//
// ***************************************************************************************************************************


void tidal_class::process_array_playlist(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.array.length;
  //printf("array found\n");
  for (x = 0; x < length; x++) {
    process_value_playlist(value->u.array.values[x], depth,x);
  }
}


// ****************************************************************************************
//
// process types in file for process playlist files (songs)
//
// ****************************************************************************************

void tidal_class::process_object_playlist(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.object.length;
  for (x = 0; x < length; x++) {
    // print_depth_shift2(depth);
    // printf("x=%d depth=%d object[%d].name = %s     \n ",x,depth, x, value->u.object.values[x].name);
    if (strcmp(value->u.object.values[x].name,"track")==0) {
      tidal_process_track=true;
    }
    if (strcmp(value->u.object.values[x].name , "href" )==0) {
      tidal_process_href=true;
    }
    if (strcmp(value->u.object.values[x].name , "process_playlist" )==0) {
      tidal_process_playlist=true;
    }
    if (strcmp(value->u.object.values[x].name , "release_date" )==0) {
      tidal_process_release_date=true;
    }
    if (strcmp(value->u.object.values[x].name , "description" )==0) {
      tidal_process_description=true;
    }
    if (strcmp(value->u.object.values[x].name , "picture" )==0) {
      tidal_process_image=true;
    }
    if (strcmp(value->u.object.values[x].name , "name" )==0) {
      tidal_process_name=true;
    }
    if (strcmp(value->u.object.values[x].name , "title" )==0) {
      tidal_process_title=true;
    }
    if (strcmp(value->u.object.values[x].name , "id" )==0) {
      tidal_process_id=true;
    }
    if (strcmp(value->u.object.values[x].name , "track_number" )==0) {
      tidal_process_track_nr=true;
    }
    if (strcmp(value->u.object.values[x].name , "items" )==0) {
      tidal_process_items=true;
    }
    if (strcmp(value->u.object.values[x].name , "url" )==0) {
      tidal_process_url=true;
    }
    if (strcmp(value->u.object.values[x].name , "duration" )==0) {
      tidal_process_duration=true;
    }
    process_value_playlist(value->u.object.values[x].value, depth+1,x);
  }
}



// ****************************************************************************************
//
// json parser start call function for process playlist (user playlist is the caller)
// do the data progcessing from get_users_albumjson (value)
//
// ****************************************************************************************

void tidal_class::process_value_playlist(json_value* value, int depth,int x) {
  std::string artist="";
  char tempname[1024];
  int j;
  int dircreatestatus;
  char downloadfilenamelong[8192];
  char downloadfilename[1024];
  char sql[1024];
  static int iconnr=0;
  MYSQL_RES *res;
  MYSQL_ROW row;
  std::string convertcommand;
  if (value == NULL) return;
  if (value->type != json_object) {
    // print_depth_shift(depth);
  }
  switch (value->type) {
    case json_none:
      //if (debug_json) fprintf(stdout,"none\n");
      break;
    case json_object:
      process_object_playlist(value, depth+1);
      break;
    case json_array:      
      process_array_playlist(value, depth+1);
      break;
    case json_integer:
      // printf("int - depth = %d x = %d   integer: %s\n", depth, x, value->u.string.ptr);
      if (tidal_process_duration) {
        printf("duation %s \n", value->u.string.ptr );
        if ( antalplaylists<maxantal ) {
          // tidal_aktiv_song[0].duration_ms = atoi(value->u.string.ptr);
        }
        tidal_process_duration=false;
      }
      //
      // not in use
      //if (debug_json) fprintf(stdout,"int: %10" PRId64 "\n", value->u.integer);
      break;
    case json_double:
      //
      // not in use
      //if (debug_json) fprintf(stdout,"double: %f\n", value->u.dbl);
      break;
    case json_string:
      // printf("string - depth = %d x = %d   string: %s\n", depth, x, value->u.string.ptr);
      // 1. sample title (ortobello Belle (Live) [Alternative Outtake] [2022 Remaster])
      if (( tidal_process_title ) && (depth==7) && (x==2)) {
        if ( antalplaylists<maxantal ) {
          if (antal==0) {
            // stack[antal]=new (struct tidal_oversigt_type);
            antalplaylists++;
          }
          // if (stack[antal]) {
            stack[antal].feed_showtxt = std::string(value->u.string.ptr);                   // hent vist tekst
            //strcpy( stack[antal]->feed_name, value->u.string.ptr );
          // }
          iconnr=0;                                                                       // reset gfx icon download counter
        }
        tidal_process_title=false;
      }
      // 2.
      // get name
      if ((tidal_process_track) && (depth==11) && (x==7)) {
        // if (stack[antal]) {
          stack[antal].feed_name = std::string(value->u.string.ptr);
        // }
        tidal_process_track=false;
      }

      if (tidal_process_duration) {
        printf("duation %s \n", value->u.string.ptr );
        if ( antalplaylists<maxantal ) {
          //printf("duation %s \n", value->u.string.ptr );
          // tidal_aktiv_song[0].duration_ms = atoi(value->u.string.ptr);
        }
        tidal_process_duration=false;
      }
      //
      // not work use
      if (( tidal_process_release_date )  && (depth==11) && (x==7)) {
        //printf("antal %d process_release_date %s \n",antal,value->u.string.ptr);
        stack[antal].feed_release_date = std::string(value->u.string.ptr);
        tidal_process_release_date=false;
      }
      if ( tidal_process_items ) {
        // set start of items in list
        tidal_process_items=false;
      }
      // gfx url
      // not in use
      if ( tidal_process_image ) {
        //printf(" tidal_playlistname %s Process_image ***** depth=%d x=%d url = %s  *********** \n",tidal_playlistname,depth,x,value->u.string.ptr);
        // get playlist cover
        if (( depth == 12 ) && ( x == 0 )) {
          // get covver file url
          stack[antal].feed_gfx_url = std::string(value->u.string.ptr);
        }
        // get song co                    get_webfilename(downloadfilename,value->u.string.ptr);ver
        if (( depth == 13 ) && ( x == 1 )) {
          // if (stack[antal]) {
            // printf("process gfx url %s \n",value->u.string.ptr);
            stack[antal].feed_gfx_url = std::string(value->u.string.ptr);
          // }
        }
        tidal_process_image = false;
      }
      // ok
      // get artist picture
      // 3.
      if ( tidal_process_url ) {
        if (( depth == 12 ) && ( x == 0 )) {
          // printf("img url %s\n", value->u.string.ptr);
          if (iconnr == 3 ) {
            // strcpy( stack[antal]->playlisturl , value->u.string.ptr );                           // playlist url
            if (stack[antal].feed_gfx_url.length()==0) {
              // check dir exist else create
              if (!(file_exists("~/tidal_gfx"))) {
                dircreatestatus = mkdir("~/tidal_gfx", S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
              }
              // get file name from url
              get_webfilename(downloadfilename,value->u.string.ptr);
              strcpy(downloadfilenamelong,localuserhomedir);
              strcat(downloadfilenamelong,"/tidal_stuf/");
              strcat(downloadfilenamelong,"tidal_gfx/");
              //strcat(downloadfilenamelong,stack[antal]->feed_showtxt);                              // add artist name to filename
              strcat(downloadfilenamelong,tidal_playlistid);
              strcat(downloadfilenamelong,"_");
              strcat(downloadfilenamelong,downloadfilename);
              for(int n=0;n<strlen(downloadfilenamelong);n++) {
                //if (downloadfilenamelong[n]=='/') downloadfilenamelong[n]=='_';
                if (downloadfilenamelong[n]==' ') downloadfilenamelong[n]=='_';
              }
              tidal_download_image(value->u.string.ptr,downloadfilenamelong);
              // strcpy( stack[antal]->feed_gfx_url, downloadfilenamelong);
              stack[antal].feed_gfx_url = downloadfilenamelong;
              convertcommand = "convert -size 320x320 ";
              convertcommand = convertcommand + downloadfilenamelong;
              convertcommand = convertcommand + " ";
              convertcommand = convertcommand + downloadfilenamelong;
              system(convertcommand.c_str());
              stack[antal].type=1;
            }
          }
          iconnr++;
        }
        tidal_process_url=false;
      }
      // OK in use playlistid
      if ( tidal_process_id ) {
        // get playlist id
        if (( depth == 9 ) && ( x == 0 )) {
          //printf("Process id %s depth = %d x = %d\n",value->u.string.ptr,depth,x);
          //printf("playlist id %s \n",value->u.string.ptr);
          strcpy(tidal_playlistid , value->u.string.ptr);          
          stack[antal].playlistid = std::string(value->u.string.ptr);
        }
        tidal_process_id=false;
      }
      //
      if ( tidal_process_name ) {
        // get playlist name
        if (( depth == 9 ) && ( x == 1 )) {
          //printf("playlist name %-30s \n",value->u.string.ptr);
          // write to log file
          // if (stack[antal]) {
            // strcpy(tidal_playlistname , value->u.string.ptr);
            // sprintf(tempname,"Tidal playlistname : %s", value->u.string.ptr);
            //write_logfile(logfile,(char *) tempname);
          // }
        }
        //
        // get artis name
        //
        if ((depth==9) && (x==1)) {
          // if (stack[antal]) {
            //printf("process_artist name %s \n", value->u.string.ptr);
            stack[antal].feed_artist = std::string(value->u.string.ptr);
          // }
        }
        // 
        // get Song name
        //
        if ((depth==9) && (x==12)) {
          if (antal==0) {
            // stack[antal]=new (tidal_oversigt_type);
          }
          // if (stack[antal]) {
            // printf("antal %d process_name %s \n",antal,value->u.string.ptr);
            stack[antal].feed_name = std::string(value->u.string.ptr);
          // }
          tidal_process_name=false;
        }
        //
        // do new record.
        //
        if ((depth==7) && (x==8)) {
          if ( antalplaylists<maxantal ) {
            antal++;
            antalplaylists++;
            /*
            if (!(stack[antal]))  {
              stack[antal]=new (tidal_oversigt_type);
            }
            */
          }
        }
      }
      // get tracknr
      if (tidal_process_track_nr) {
        tidal_process_track_nr=false;
        //printf(" text %s \n",value->u.string.ptr);
        // if (stack[antal]) strcpy( stack[antal]->feed_artist , value->u.string.ptr );
      }
      break;
    case json_boolean:
      //if (debug_json) fprintf(stdout,"bool: %d\n", value->u.boolean);
      break;
  }
  if (antal>0) antalplaylists=antal-1; else antalplaylists=0;
}


// Secret 
// vxOmFp39rweIVD2rb20qmpETsoAECwhGUdnPIPSXq4g=


// ****************************************************************************************
// IN USE IN MAIN startup
// ****************************************************************************************
//
// get users token (works and in use)
//
// ****************************************************************************************

int tidal_class::get_access_token(char *loginbase64) {
  // lib curl stuf
  char curlstring[8192];
  FILE *tokenfil=NULL;
  int error=0;
  struct curl_slist *header = NULL;
  struct curl_slist *chunk = NULL;
  int httpCode=0;
  std::string auth_kode="Authorization: Basic ";
  auth_kode=auth_kode + loginbase64;
  std::string tmp;
  std::string response_string;
  CURLcode res;  
  std::string userfilename="tidal_token.json";
  std::string base64;
  FILE *userfile;
  CURL *curl = curl_easy_init();
  printf("Tidal token read\n");
  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL, TIDAL_TOKEN_URL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_curl_writeFunction);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt (curl, CURLOPT_VERBOSE, 0L);
    header = curl_slist_append(header, auth_kode.c_str());
    std::string postfields = "grant_type=client_credentials&client_id=Nq5WQmVhv2L7QWQO";
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postfields.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE,strlen(postfields.c_str()));
    curl_easy_setopt(curl, CURLOPT_POST, 1);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
    res = curl_easy_perform(curl);
    userfile=fopen(userfilename.c_str(),"w");
    if (userfile) {
      // curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
      // res = curl_easy_perform(curl);
      fwrite(response_string.c_str(), 1, response_string.length(), userfile);
      fclose(userfile);
    }
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
    }
    // always cleanup
    curl_easy_cleanup(curl);
    if (httpCode == 200) error=0; else error=1;
  }
  /*
  sprintf(curlstring,"/bin/curl -v -X POST -H 'Authorization: Basic %s' -d 'grant_type=client_credentials' -d 'client_id=%s' https://auth.tidal.com/v1/oauth2/token > tidal_token.json",loginbase64,"Nq5WQmVhv2L7QWQO");
  error=system(curlstring);
  */
  if (error) {
    printf("System call error.\n");    
    write_logfile(logfile,(char *) "Tidal token read fault.");
  } else {
    system("/bin/grep -o '\"access_token\":\"[^\"]*' tidal_token.json | /bin/sed 's/\"//g' | /bin/sed 's/access_token://g' > tidal_token.txt");
    tokenfil=fopen("tidal_token.txt","r");
    if (tokenfil) {
      fgets(tidaltoken,sizeof tidaltoken,tokenfil);
      fclose(tokenfil);
      printf("Tidal token read OK.\n");
      write_logfile(logfile,(char *) "Tidal token read OK");
    } else strcpy(tidaltoken,"");
    // clean up
    std::remove("tidal_token.json"); // delete file
    std::remove("tidal_token.txt");  // delete file
  }
  if (error) return(0); else return(1);
}



// ****************************************************************************************
//
// Delete tidal playlist record from view and all record in playlist and songs in db
//
// ****************************************************************************************


bool tidal_class::delete_record_in_view(long tidalknapnr) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  long n;
  long db_recnr;
  std::string playlistid;
  std::string sql_delete;
  std::string tmptxt;
  std::string filetoremove="";
  conn = mysql_init(NULL);
  mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, "mythtvcontroller", 0, NULL, 0);
  n=tidalknapnr;
  if (do_show_tidal_search_oversigt==false) {
    db_recnr=stack[n].intnr;
    playlistid = stack[n].playlistid;
    if (tidalknapnr<=stack.size()) {
      // remove element from view
      stack.erase(stack.begin()+n);    // remove element from vector    
      // delete from db
      antalplaylists--;  
      // clean up in db to.
      if (atoi(stack[tidalknapnr].playlistid.c_str())>0) {
        sql_delete = fmt::format("delete from mythtvcontroller.tidalcontentplaylist where playlistid='{}' limit 1", playlistid);
        mysql_query(conn,sql_delete.c_str());
        res = mysql_store_result(conn);
        // delete files from playlist in disk
        sql_delete = fmt::format("select playpath from mythtvcontroller.tidalcontent where playlistid='{}'",playlistid);
        mysql_query(conn,sql_delete.c_str());
        res = mysql_store_result(conn);
        if (res) {
          while ((row = mysql_fetch_row(res)) != NULL) {
            printf("Song file to delete : %s \n",row[0]);
            tmptxt = fmt::format("Song file to delete :{}",row[0]);
            write_logfile(logfile,(char *) tmptxt.c_str());
            int foundwavfile=filetoremove.find(".wav");
            if ((filetoremove.length()>0) && (foundwavfile != 0)) {
              remove(filetoremove.c_str());
            }
          }
        } else {
          // printf("Tidal No song to delete on playlist %s \n",stack[tidalknapnr].playlistid);
          tmptxt = fmt::format("Tidal No song to delete on playlist: {}",stack[tidalknapnr].playlistid);
          write_logfile(logfile,(char *) tmptxt.c_str());
        }
        sql_delete = fmt::format("delete from mythtvcontroller.tidalcontent where playlistid='{}'",playlistid);
        mysql_query(conn,sql_delete.c_str());
        res = mysql_store_result(conn);
      }
    }
  } else {
    db_recnr=stack_search[n].intnr;
    playlistid = stack_search[n].playlistid;
    if (tidalknapnr<=stack_search.size()) {
      // remove element from view
      stack_search.erase(stack_search.begin()+n);    // remove element from vector    
      // delete from db
      antalplaylists--;  
      // clean up in db to.
      if (atoi(stack_search[tidalknapnr].playlistid.c_str())>0) {
        sql_delete = fmt::format("delete from mythtvcontroller.tidalcontentplaylist where playlistid='{}' limit 1", playlistid);
        mysql_query(conn,sql_delete.c_str());
        res = mysql_store_result(conn);
        // delete files from playlist in disk
        sql_delete = fmt::format("select playpath from mythtvcontroller.tidalcontent where playlistid='{}'",playlistid);
        mysql_query(conn,sql_delete.c_str());
        res = mysql_store_result(conn);
        if (res) {
          while ((row = mysql_fetch_row(res)) != NULL) {
            printf("Song file to delete : %s \n",row[0]);
            tmptxt = fmt::format("Song file to delete :{}",row[0]);
            write_logfile(logfile,(char *) tmptxt.c_str());
            int foundwavfile=filetoremove.find(".wav");
            if ((filetoremove.length()>0) && (foundwavfile != 0)) {
              remove(filetoremove.c_str());
            }
          }
        } else {
          // printf("Tidal No song to delete on playlist %s \n",stack_search[tidalknapnr].playlistid);
          tmptxt = fmt::format("Tidal No song to delete on playlist: {}",stack_search[tidalknapnr].playlistid);
          write_logfile(logfile,(char *) tmptxt.c_str());
        }
        sql_delete = fmt::format("delete from mythtvcontroller.tidalcontent where playlistid='{}'",playlistid);
        mysql_query(conn,sql_delete.c_str());
        res = mysql_store_result(conn);
      }
    }
  }
  if (conn) mysql_close(conn);
  return(1);
}


// ****************************************************************************************
//
// get uers playlist from file tidal_playlists.txt
//
// ****************************************************************************************


int tidal_class::get_playlist_from_file(char *filename) {
  FILE *fp;
  char *playlisttxt=NULL;
  ssize_t read;
  size_t len=0;
  bool readok=false;
  fp=fopen(filename,"r");
  if (!fp) {
    return(0);
  } else {
    readok=true;
    while ((read = getline(&playlisttxt , &len, fp)) != -1) {
      playlisttxt[strcspn(playlisttxt,"\n")]=0;                                   // remove \n from string
      if (playlisttxt) {
        if (*playlisttxt='#') {
          get_users_album((char *) playlisttxt);                                      // download album to db (works if users have a account (enable or not))
          // tidal_oversigt.tidal_get_artists_all_albums((char *) playlisttxt,true);       //
        }
      }
    }
    fclose(fp);
  }
  if (playlisttxt) free(playlisttxt);
  return(1);
}


// ****************************************************************************************
//
// use tidal_artistlists.txt to download.
// download all record json info and update db from artistid from the file
//
// ****************************************************************************************

// sub func
// used in main startup

bool checkartistdbexist() {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  char *database = (char *) "mythtvcontroller";
  std::string antal="0";
  conn=mysql_init(NULL);
  if (conn) {
    mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
    mysql_query(conn,"SELECT count(playlistname) FROM mythtvcontroller.tidalcontentplaylist");
    res = mysql_store_result(conn);
    if (res) {
      while ((row = mysql_fetch_row(res)) != NULL) {
        antal = row[0];
      }
    }
  }
  if (conn) mysql_close(conn);
  if (atoi(antal.c_str())>0) return(true); else return(false);
}


// **************************************************************************
//
// update editor
//
// **************************************************************************

int tidal_class::get_artist_from_file_and_update_for_editor(char *filename) {
  FILE *fp;
  char *artistidtxt=NULL;
  ssize_t read;
  size_t len=0;
  bool readok=false;
  if (strlen(filename)==0) {
    // open default name
    fp=fopen("tidal_start_artistlists.txt","r");
  } else {
    fp=fopen(filename,"r");
  }
  if (fp) {
    readok=true;
    while ((read = getline(&artistidtxt , &len, fp)) != -1) {
      artistidtxt[strcspn(artistidtxt,"\n")]=0;                                   // remove \n from string
      if (artistidtxt) {
        if (*artistidtxt!='#') {
          tidal_start_playlist_array.push_back( artistidtxt );
        }
      }
    }
    readok=true;
    fclose(fp);
  }
  if (artistidtxt) free(artistidtxt);
  if (readok) return(1); else return(0);
}



// **************************************************************************
//
// save editor
//
// **************************************************************************

int tidal_class::save_tidal_artistlist(char *filename) {
  int nr=0;
  std::ofstream ofs;
  ofs.open("tidal_start_artistlists.txt", std::ofstream::out | std::ofstream::trunc);
  if (ofs.is_open()) {
    do {
        if (tidal_start_playlist_array[nr].length()) {
            ofs << tidal_start_playlist_array[nr] << std::endl;
        }
        nr++;
    } while (nr<tidal_start_playlist_array.size());
    ofs.close();
  }
  return(1);
}


// ****************************************************************************************
//
// download albums from file.
//
// ****************************************************************************************

int tidal_class::get_artist_from_file(char *filename, bool update_start_playlist,bool updatedb,bool search_artist_name) {
  FILE *fp;
  char *artistidtxt=NULL;
  ssize_t read;
  size_t len=0;
  bool readok=false;
  if (strlen(filename)==0) {
    // open default name
    fp=fopen("tidal_start_artistlists.txt","r");
  } else {
    fp=fopen(filename,"r");
  }
  if (fp) {
    readok=true;
    while ((read = getline(&artistidtxt , &len, fp)) != -1) {
      artistidtxt[strcspn(artistidtxt,"\n")]=0;                                   // remove \n from string
      if (artistidtxt) {
        if (*artistidtxt!='#') {
          if (tidal_get_artists_all_albums((char *) artistidtxt,true,updatedb,search_artist_name)) {
            sleep(3);
          }
          if (update_start_playlist) tidal_start_playlist_array.push_back( artistidtxt );
        }
      }
    }
    readok=true;
    fclose(fp);
    write_logfile(logfile,(char *) "Tidal loaded artist from file tidal_start_artistlists.txt");
  } else write_logfile(logfile,(char *) "Tidal artist file (tidal_start_artistlists.txt) not found.");
  if (artistidtxt) free(artistidtxt);
  show_update_process_string="";
  show_update_process_artist="";
  do_setup_tidal_start_entry=false;
  opdatere_tidal_oversigt((char *) "");
  if (readok) return(1); else return(0);
}



// ****************************************************************************************
//
// get uers playlist
//
// ****************************************************************************************


/*

/bin/curl -X GET 'https://openapi.tidal.com/users/{userId}/playlists

limit=limit
sessionid=sessionid
countryCode=countryCode


play playlist https://listen.tidal.com/playlist/{playlistid xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx}
play playalbum https://listen.tidal.com/album/{playlistid xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx}

eks https://listen.tidal.com/playlist/f9075c2c-efe5-45ed-a68e-f3a1ef36ec8e



*/

char* replace_char(char* str, char find, char replace) {
    char *current_pos = strchr(str,find);
    while (current_pos) {
        *current_pos = replace;
        current_pos = strchr(current_pos,find);
    }
    return str;
}


// ******************************************************************************************************
//
// works and in use (Retrieve album details by TIDAL album id.)
//
// get/download to db albumid (json file) (process data in json file to db)
//
// return true on ok 0 on error
//
// ******************************************************************************************************


int tidal_class::get_users_album(char *albumid) {
  int error;
  char curlstring[8192];
  struct stat filestatus;
  char *file_contents;
  int file_size;
  FILE *json_file;
  json_char* json;
  json_value* value;
  bool dbexist;
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  MYSQL_RES *res1;
  MYSQL_ROW row1;
  char *database = (char *) "mythtvcontroller";
  char sql[8192];
  int curl_error;
  bool playlistexist;
  conn = mysql_init(NULL);
  loaded_antal=0;
  int refid;
  unsigned int tidal_playlistantal=0;
  unsigned int tidal_playlistantal_loaded=0;
  bool tidalplaylistloader_done=false;
  bool playlistsongexist=false;
  dbexist=false;
  std::string json_album_file_name;
  std::string logdata;
  int tt=0;
  // if albumid is not 0
  if (strlen(albumid)>1) {
    try {
      clean_tidal_oversigt();
      if (conn) {
        if (mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0)) {
          mysql_error(conn);
          //exit(1);
        }
        mysql_query(conn,"set NAMES 'utf8'");
        res = mysql_store_result(conn);
        // test about rss table exist
        mysql_query(conn,"SELECT feedtitle from mythtvcontroller.tidalcontentarticles limit 1");
        res = mysql_store_result(conn);
        if (res) {
          while ((row = mysql_fetch_row(res)) != NULL) {
            dbexist = true;
          }
        }
      }
      if (dbexist==false) {
        // backup
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontent (name varchar(255),paththumb text,playpath varchar(255), playlistid varchar(255) ,play_count bigint ,id int NOT NULL AUTO_INCREMENT) ENGINE=MyISAM DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          // fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create db (spotify songs)
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentarticles (name varchar(255),paththumb text,gfxfilename varchar(255),player varchar(255),playlistid varchar(255),artist varchar(255),id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          // fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create db (spotify playlists)
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentplaylist (playlistname varchar(255),paththumb text,playlistid varchar(255),release_date DATE,artistid varchar(255) ,play_count bigint, nr_of_songs int , lastplayed datetime ,id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          // fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create db (tidal artist table)
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentartist (artistname varchar(255),paththumb text,artistid varchar(255),id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          // fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create index for playlist
        sprintf(sql,"CREATE UNIQUE INDEX tidalcontent_playpath_IDX USING BTREE ON mythtvcontroller.tidalcontent (playpath)");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          // fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
      }
    }
    catch (...) {
      write_logfile(logfile,(char *) "Error process Tidal playlist.");
    }
  
    // ************************
    //
    // get album by libcurl used by get_users_songs
    //
    if (tidal_get_album_items(albumid)!=200) {                                 // download json file for albumid
      write_logfile(logfile,(char *) "Tidal - Error download json file.");
    }
    //
    //
    // ************************  
    json_album_file_name = localuserhomedir;
    json_album_file_name = json_album_file_name + "/";
    json_album_file_name = "tidal_users_album_";
    json_album_file_name = json_album_file_name + albumid;
    json_album_file_name = json_album_file_name + ".json";
    stat(json_album_file_name.c_str(), &filestatus);                              // get file info
    file_size = filestatus.st_size;                                               // get filesize
    if ((conn) && (file_size>0)) {
      file_contents = (char*) malloc(filestatus.st_size);                           // get some work mem
      json_file = fopen(json_album_file_name.c_str(), "r");
      if (fread(file_contents, file_size, 1, json_file ) != 1 ) {
        write_logfile(logfile,(char *) "error load tidal album ......");
        fclose(json_file);
      }
      json = (json_char*) file_contents;
      try {
        value = json_parse(file_contents,file_size);                                  // parser
        process_value_playlist(value, 0,0);                                           // fill stack array
        json_value_free(value);                                                       // json clean up    
        if (file_contents) free(file_contents);                                       // free memory again
      }
      catch (...) {
        write_logfile(logfile,(char *) "error process json file.");
      }
      tt=0;
      while(tt<antalplaylists) {
        // check if playlist exist
        playlistexist=false;
        refid = 0;
        snprintf(sql,sizeof(sql),"select id from mythtvcontroller.tidalcontent where name like '%s' limit 1", albumid);
        mysql_query(conn,sql);
        res = mysql_store_result(conn);
        if (res) {
          while ((row = mysql_fetch_row(res)) != NULL) {
            refid=atoi(row[0]);
            playlistexist=true;
          }
        }
        //
        // create playlist in db
        //
        replace_char((char *) stack[tt].feed_gfx_url.c_str(), '\'', '_');
        replace_char((char *) stack[tt].feed_showtxt.c_str(), '\'', '_');
        // replace_char((char *) stack[tt].feed_showtxt.c_str(), '\'', '_');

        //replace_char(stack[tt]->feed_gfx_url, '/', '_');
        std::string sql1;
        if (!(playlistexist)) {
          // snprintf(sql,sizeof(sql),"insert into mythtvcontroller.tidalcontent (name,paththumb, playpath, playlistid ,id) values ('%s','%s','%s',%d)", albumid , stack[0]->feed_gfx_url, albumid, "", 0 );
          sql1 = fmt::format("insert into mythtvcontroller.tidalcontent (name,paththumb, playpath, playlistid, play_count ,id) values ('{}','{}','{}',{})", albumid , stack[0].feed_gfx_url, albumid, "",0 , 0 );
          //fprintf(stdout,"SQL : %s\n",sql);
          if (mysql_query(conn,sql1.c_str())!=0) {
            write_logfile(logfile,(char *) "mysql create table error.");
            fprintf(stdout,"ERROR SQL : %s\n",sql);
          }          
          res=mysql_store_result(conn);
        }
        playlistexist=false;
        snprintf(sql,sizeof(sql),"select id from mythtvcontroller.tidalcontentplaylist where playlistid like '%s' limit 1", albumid );
        mysql_query(conn,sql);
        res = mysql_store_result(conn);
        if (res) {
          while ((row = mysql_fetch_row(res)) != NULL) {
            playlistexist=true;
          }
        }
        //
        // check if exist
        //  
        playlistsongexist=false;      
        snprintf(sql,sizeof(sql),"select id from mythtvcontroller.tidalcontentarticles where name like '%s' and paththumb like '%s' and gfxfilename like '%s' and player like '%s' and playlistid like '%s' and artist like '%s')", (char *) stack[tt].feed_showtxt.c_str() ,(char *) stack[tt].feed_gfx_url.c_str() ,(char *) stack[tt].feed_gfx_url.c_str(),(char *) stack[tt].playlisturl.c_str(), albumid ,(char *) stack[tt].feed_artist.c_str() );
        mysql_query(conn,sql);
        res = mysql_store_result(conn);
        if (res) {
          while ((row = mysql_fetch_row(res)) != NULL) {
            playlistsongexist=true;
          }
        }
        //
        // insert record created if not exist ( song name )
        //
        if (playlistsongexist==false) {
          snprintf(sql,sizeof(sql),"insert into mythtvcontroller.tidalcontentarticles (name,paththumb,gfxfilename,player,playlistid,artist,id) values ('%s','%s','%s','%s','%s','%s',%d)",(char *) stack[tt].feed_showtxt.c_str() ,(char *) stack[tt].feed_gfx_url.c_str() , (char *) stack[tt].feed_gfx_url.c_str() ,(char *) stack[tt].playlisturl.c_str(), albumid ,(char *) stack[tt].feed_artist.c_str() , 0 );
          if (mysql_query(conn,sql)!=0) {
            write_logfile(logfile,(char *) "mysql create table error.");
            fprintf(stdout,"Error SQL : %s\n",sql);
          }
          mysql_store_result(conn);
        }
        //
        // insert record created playlist if not exist ( playlist name )
        //  
        if (playlistexist==false) {
          snprintf(sql,sizeof(sql),"insert into mythtvcontroller.tidalcontentplaylist "
          "(playlistname,paththumb,playlistid,release_date,artistid, play_count, nr_of_songs, lastplayed ,id) "
          "values (\"%s\",'%s','%s','%s','%s',%d,0,now(),%d)", 
          (char *) stack[tt].feed_showtxt.c_str() ,
          (char *) stack[tt].feed_gfx_url.c_str(), 
          albumid,
          (char *) stack[tt].feed_release_date.c_str(),
          (char *) stack[tt].feed_artist.c_str(),
          0 , 
          stack[tt].numberOfTracks);

          //fprintf(stdout,"SQL : %s\n",sql);
          if (mysql_query(conn,sql)!=0) {
            write_logfile(logfile,(char *) "mysql create table error.");
            fprintf(stdout,"Error SQL : %s\n",sql);
          }
          mysql_store_result(conn);
          logdata="TIDAL Update album id ";
          logdata=logdata + albumid;
          write_logfile(logfile,(char *) logdata.c_str());
        }
        tt++;
      }
      mysql_close(conn);
    }
    if (antalplaylists) return(1); else return(0);
  } else return(0);
}



// ****************************************************************************************
//
// NEW function works
//
// Retrieve a list of albums by TIDAL artist id.
//
// get allbum by artistid (download json file)
//
// return other that 200 if fault
// 200 on ok
//
// ****************************************************************************************

int tidal_class::tidal_get_album_by_artist(char *artistid) {
  bool dir_exist=true;
  std::string userfilename;
  FILE *userfile;
  std::string auth_kode;
  std::string response_string;
  std::string url;
  char post_playlist_data[4096];
  int httpCode=0;
  CURLcode res;
  struct curl_slist *header = NULL;
  char *devid=NULL;
  auth_kode="Authorization: Bearer ";
  auth_kode=auth_kode + tidaltoken;
  // old url="https://openapi.tidal.com/artists/"; // old ver
  url=TIDAL_ARTIST_URL;
  url= url + artistid;
  // old url= url + "/albums?countryCode=US&offset=0&limit=100";
  url= url + "?countryCode=US&offset=0&limit=100&include=albums";
  userfilename = localuserhomedir;
  userfilename = userfilename + "/";
  userfilename = userfilename + "tidal_stuf/";
  std::error_code ec;
  std::filesystem::create_directory(userfilename, ec);
  if (ec) {
    dir_exist=false;
    std::cerr << "Error create tidal_stuf dir" << "\n";
  }
  if (dir_exist) {
    userfilename = userfilename + "tidal_artist_playlist_";
    userfilename = userfilename + artistid;
    userfilename = userfilename + ".json";
    
    if (!(std::filesystem::is_regular_file(userfilename.c_str()))) {
      // use libcurl
      curl_global_init(CURL_GLOBAL_ALL);
      CURL *curl = curl_easy_init();
      if ((curl) && (strlen(auth_kode.c_str())>0)) {
        // header = curl_slist_append(header, "accept: application/vnd.tidal.v1+json");
        header = curl_slist_append(header, auth_kode.c_str());
        header = curl_slist_append(header, "Content-Type: application/vnd.tidal.v1+json");
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        // ask libcurl to use TLS version 1.3 or later
        curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_file_write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, true);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);                                    // enable stdio echo
        curl_easy_setopt(curl, CURLOPT_HEADER, 0L);
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
        curl_easy_setopt(curl, CURLOPT_POST, 0);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");
        userfile=fopen(userfilename.c_str(),"w");
        if (userfile) {
          curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
          res = curl_easy_perform(curl);
          fclose(userfile);
        }
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);                   // get result in httpCode
        if (res != CURLE_OK) {
          fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
        }
        // always cleanup
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        if (httpCode == 200) {
          return(200);
        }
      } else {
        write_logfile(logfile,(char *) "Tidal curl fault");
      }
    } else {
      // file exist.
      // check if file size is ok.
      const auto bytes = std::filesystem::file_size(userfilename, ec);
      if (bytes>0) httpCode=200; else  httpCode=-1;
    }
  }
  return(httpCode);
}



// ****************************************************************************************
//
// Update (load) user collections NOT IN USE
//
// ****************************************************************************************
// ID 131776836
// client id Nq5WQmVhv2L7QWQO

// secret
// vxOmFp39rweIVD2rb20qmpETsoAECwhGUdnPIPSXq4g=


int tidal_class::opdatere_tidal_userCollections2(char *uid) {
  std::string url;
  int error;
  std::string localuserhomedir;
  localuserhomedir = getenv("HOME");
  url="curl -X GET " + std::string(TIDAL_USER_COLLECTIONS_URL);
  url = url + "131776836";
  url = url + "/relationships/albums?countryCode=US&locale=en-US&include=albums' -H 'Accept: application/json' -H 'Content-Type: application/json' -H 'accept: application/vnd.api+json' -H 'Authorization: Bearer ";
  url = url + + tidaltoken;
  url = url + "'  > ";
  url = url + localuserhomedir;
  url = url + "/";
  url = url + "tidal_usercollection_result.json";
  // printf("url %s \n",url.c_str());
  error=system(url.c_str());
  if (error!=0) {
    fprintf(stderr,"Curl error get user collections\n");
    exit(0);
  }
  return(1);
}



// ****************************************************************************************
//
// Get userCollections
//
// ****************************************************************************************

  
int tidal_class::opdatere_tidal_userCollections(char *uid) {

  std::string userfilename;
  FILE *userfile;
  std::string auth_kode;
  std::string response_string;
  std::string url;
  char post_playlist_data[4096];
  int httpCode=0;
  CURLcode res;
  struct curl_slist *header = NULL;
  char *devid=NULL;
  auth_kode="Authorization: Bearer ";
  auth_kode=auth_kode + tidaltoken;
  url = TIDAL_USER_COLLECTIONS_URL;
  url = url + uid;
  url = url + "?countryCode=US&offset=0&limit=100&include=albums";
  userfilename = localuserhomedir;
  userfilename = userfilename + "/";
  userfilename = userfilename + "tidal_usercollection_result.json";
  // use libcurl
  curl_global_init(CURL_GLOBAL_ALL);
  CURL *curl = curl_easy_init();
  if ((curl) && (strlen(auth_kode.c_str())>0)) {
    // header = curl_slist_append(header, "accept: application/vnd.tidal.v1+json");
    header = curl_slist_append(header, auth_kode.c_str());
    header = curl_slist_append(header, "Content-Type: application/vnd.tidal.v1+json");
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    // ask libcurl to use TLS version 1.3 or later
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_file_write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, true);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);                                    // enable stdio echo
    curl_easy_setopt(curl, CURLOPT_HEADER, 0L);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
    curl_easy_setopt(curl, CURLOPT_POST, 0);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");
    userfile=fopen(userfilename.c_str(),"w");
    if (userfile) {
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
      res = curl_easy_perform(curl);
      fclose(userfile);
    }
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);                   // get result in httpCode
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
    }
    // always cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    if (httpCode == 200) {
      return(200);
    }
  } else {
    write_logfile(logfile,(char *) "Tidal curl fault");
  }
  return(httpCode);

}




// ****************************************************************************************
//
// works ( used by get_users_album )
// 
// get/download album items (download json file)
//
// Retrieve a list of album items - tracks & videos - 
// by TIDAL album id. This endpoint require additional pagination-related properties: 
// 'offset' and 'limit'. The 'items' property in the response might contain both tracks and videos that can be distinguished 
// by the 'artifactType' property.
//
// return 0 if fault tidal_get_album_items
// ok http return code
//
// ****************************************************************************************

int tidal_class::tidal_get_album_items(char *albumid) {
  std::string userfilename;
  FILE *userfile;
  std::string auth_kode;
  std::string response_string;
  std::string url;
  char post_playlist_data[4096];
  int httpCode=0;
  CURLcode res;
  struct curl_slist *header = NULL;
  char *devid=NULL;
  auth_kode="Authorization: Bearer ";
  auth_kode=auth_kode + tidaltoken;
  // url="https://openapi.tidal.com/albums/";
  url=TIDAL_ALBUM_URL;
  // url=TIDAL_ALBUM_URL;
  url=url + albumid;
  url=url + "/items?countryCode=US&offset=0&limit=100";
  userfilename = localuserhomedir;
  userfilename = userfilename + "/";
  userfilename = "tidal_users_album_";
  userfilename = userfilename + albumid;
  userfilename = userfilename + ".json";
  // use libcurl
  curl_global_init(CURL_GLOBAL_ALL);
  CURL *curl = curl_easy_init();
  if ((curl) && (strlen(auth_kode.c_str())>0)) {
    // header = curl_slist_append(header, "accept: application/vnd.tidal.v1+json");
    header = curl_slist_append(header, auth_kode.c_str());    
    header = curl_slist_append(header, "Content-Type: application/vnd.tidal.v1+json");
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    // ask libcurl to use TLS version 1.3 or later
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_file_write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, true);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);                                    // enable stdio echo
    curl_easy_setopt(curl, CURLOPT_HEADER, 0L);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
    curl_easy_setopt(curl, CURLOPT_POST, 0);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");
    userfile=fopen(userfilename.c_str(),"w");
    if (userfile) {
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
      res = curl_easy_perform(curl);
      fclose(userfile);
    }
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
    }
    // always cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();
  }
  return(httpCode);
}


tidal_oversigt_type new_tidal_record;


void print_depth_shift2(int depth) {
  bool debug_json=false;
  int j;
  for (j=0; j < depth; j++) {
    fprintf(stdout," ");
  }
}


// ****************************************************************************************
//
// fast file exist test func
//
// ****************************************************************************************

inline bool file_exists(const std::string& name) {
  struct stat buffer;   
  return (stat (name.c_str(), &buffer) == 0); 
}


std::string escapeSingleQuotesOss(const std::string& input) {
  std::ostringstream oss;
  for (char c : input) {
    if (c == '\'') {
      oss << "''"; // Escape apostrof
    } else {
      oss << c;
    }
  }
  return oss.str();
}


// ****************************************************************************************
//
// get all albums by artistid,force download + create db if not exist from file tidal_get_album_by_artist.txt
//
// ****************************************************************************************
//
// MAIN CALL
//

int tidal_class::tidal_get_artists_all_albums(char *artistid,bool force,bool create_db_records,bool search_artist_name) {
  int httpcode;
  std::string logdata;
  struct stat filestatus;
  long file_size;
  char *file_contents;
  json_char* json;
  json_value* value;
  FILE *json_file;
  std::string tidal_artis_playlist_file;
  // mysql stuf
  // char sql[2048];
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  char *database = (char *) "mythtvcontroller";
  bool playlistexist;
  int recnr=0;
  bool dbexist=false;
  int create_new_record_antal=0;
  int created_playlist;
  std::string sqll;
  std::string last_artist="";
  // process json artist file after create file name  
  // tidal_artist_playlist_$artistid.json have the data
  tidal_artis_playlist_file = localuserhomedir;
  tidal_artis_playlist_file = tidal_artis_playlist_file + "/tidal_stuf/";
  tidal_artis_playlist_file = tidal_artis_playlist_file + "tidal_artist_playlist_";
  tidal_artis_playlist_file = tidal_artis_playlist_file + artistid;
  tidal_artis_playlist_file = tidal_artis_playlist_file + ".json";
  if ((!(file_exists(tidal_artis_playlist_file))) || (force)) {
    // download artist album json file
    // filename is tidal_artist_playlist_{playlistid}.json
    httpcode=tidal_get_album_by_artist(artistid);                                       // (download all albums in in one json file by artistid)
    if ((httpcode==200) || (httpcode==207)) {
      stat(tidal_artis_playlist_file.c_str(), &filestatus);                             // get file info
      file_size = filestatus.st_size;                                                   // get filesize
      if (file_size>0) {
        file_contents = (char*) malloc(filestatus.st_size);                             // get some work mem
        json_file = fopen(tidal_artis_playlist_file.c_str(), "r");                      // load jons file to process
        if (json_file) {
          while(!(feof(json_file))) {
            fread(file_contents,file_size,1,json_file);
          }
          fclose(json_file);
        }
        json = (json_char*) file_contents;                                              // make pointer
        // check artist is the right one.
        bool loadartist;
        loadartist=false;
        std::string fundetartist="";
        fundetartist=getArtistName(file_contents);
        if (fundetartist.length()>0) {
          // make all to lower case. then we can search in the string.
          std::string tolow_keybuffer=keybuffer1;
          std::string tolow_fundetartist=fundetartist;
          transform(tolow_keybuffer.begin(),tolow_keybuffer.end(),tolow_keybuffer.begin(),::tolower);
          transform(tolow_fundetartist.begin(),tolow_fundetartist.end(),tolow_fundetartist.begin(),::tolower);

          if ((!tolow_keybuffer.empty()) && (tolow_fundetartist.find(tolow_keybuffer) != std::string::npos)) {
            printf("Keybuffer = %s fundet artist in json = %s \n",keybuffer1.c_str(),fundetartist.c_str());
            loadartist = true;
          }
        }
        //
        // if search_artist_name is false then loadartist is true (load all albums by search string)
        // if search_artist_name is true then loadartist is true if artist name is found in json file.
        //
        if (search_artist_name==false) loadartist=true;
        if (loadartist) {
          try {
            printf("\n\nTidal File to load: %s \n ",tidal_artis_playlist_file.c_str());
            value = json_parse(file_contents,file_size);                                  // parser create value obj
            antal=-1;                                                                     // reset antal
            antalplaylists=0;                                                             // reset antal

            process_value(value, 0);                             // process to stack variable
                
            if (file_contents) free(file_contents);                                       // free memory again
            json_value_free(value);                                                       // json clean up
            // the array is ready
            conn=mysql_init(NULL);
            if (conn) {
              mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
              mysql_query(conn,"set NAMES 'utf8'");
              res = mysql_store_result(conn);        
              mysql_query(conn,"desc mythtvcontroller.tidalcontentarticles");
              res = mysql_store_result(conn);
              if (res) {
                while ((row = mysql_fetch_row(res)) != NULL) {
                  dbexist = true;
                }
              }
              if (dbexist==false) {
                // create db (tidal songs table)           
                sqll="CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontent (name varchar(255),paththumb text,playpath varchar(255), playlistid varchar(255) , play_count bigint,id int NOT NULL AUTO_INCREMENT KEY) ENGINE=MyISAM DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci";
                if (mysql_query(conn,sqll.c_str())!=0) {
                  write_logfile(logfile,(char *) "mysql create table error.");
                  fprintf(stdout,"SQL : %s\n",sqll.c_str());
                }
                res = mysql_store_result(conn);
                // create db (tidal playlist table)
                sqll="CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentarticles (name varchar(255),paththumb text,gfxfilename varchar(255),player varchar(255),playlistid varchar(255),artist varchar(255),id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci";
                if (mysql_query(conn,sqll.c_str())!=0) {
                  write_logfile(logfile,(char *) "mysql create table error.");
                  fprintf(stdout,"SQL : %s\n",sqll.c_str());
                }
                res = mysql_store_result(conn);
                // create db (tidal playlists table)
                sqll = "CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentplaylist (playlistname varchar(255),paththumb text,playlistid varchar(255),release_date DATE,artistid varchar(255) ,play_count bigint, nr_of_songs int , lastplayed datetime ,id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci";
                if (mysql_query(conn,sqll.c_str())!=0) {
                  write_logfile(logfile,(char *) "mysql create table error.");
                  fprintf(stdout,"SQL : %s\n",sqll.c_str());
                }
                res = mysql_store_result(conn);
                // create db (tidal artist table)
                sqll = "CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentartist (artistname varchar(255),paththumb text,artistid varchar(255),id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci";
                if (mysql_query(conn,sqll.c_str())!=0) {
                  write_logfile(logfile,(char *) "mysql create table error.");
                  fprintf(stdout,"SQL : %s\n",sqll.c_str());
                }
                sqll = "CREATE UNIQUE INDEX IF NOT EXISTS tidalcontentartist_artistid_IDX USING BTREE ON mythtvcontroller.tidalcontentartist (artistid)";
                if (mysql_query(conn,sqll.c_str())!=0) {
                  write_logfile(logfile,(char *) "mysql create index error.");
                  fprintf(stdout,"SQL : %s\n",sqll.c_str());
                }
                res = mysql_store_result(conn);
                // create index for playlist
                sqll = "CREATE UNIQUE INDEX IF NOT EXISTS tidalcontent_playpath_IDX USING BTREE ON mythtvcontroller.tidalcontent (playpath)";
                if (mysql_query(conn,sqll.c_str())!=0) {
                  write_logfile(logfile,(char *) "mysql create table error.");
                  fprintf(stdout,"SQL : %s\n",sqll.c_str());
                }
                res = mysql_store_result(conn);
    

                sqll = "CREATE INDEX IF NOT EXISTS playlistid USING BTREE ON mythtvcontroller.tidalcontentplaylist (playlistid)";
                if (mysql_query(conn,sqll.c_str())!=0) {
                  write_logfile(logfile,(char *) "mysql create index error.");
                  fprintf(stdout,"SQL : %s\n",sqll.c_str());
                }
              }
              res = mysql_store_result(conn);
              //
              // create all playlists in db if not exist
              //  
              // Husk antal
              recnr=0;
              created_playlist=0;
              create_new_record_antal=antalplaylists;
              // logdata = "TIDAL Create playlist's for Artist : ";
              // logdata = logdata + stack[recnr].feed_artist;
              write_logfile(logfile,(char *) logdata.c_str());
              while (recnr<stack.size()) {
                // check if exist
                playlistexist = false;
                sqll="select playlistid from mythtvcontroller.tidalcontentplaylist where playlistid like '";
                sqll = sqll + stack[recnr].playlistid;
                sqll = sqll + "'";
                mysql_query(conn,sqll.c_str());
                res = mysql_store_result(conn);
                if (res) {
                  while ((row = mysql_fetch_row(res)) != NULL) {
                    playlistexist = true;
                  }
                }
                // if do not exist create in db playlist
                
                if ((create_db_records) && ( playlistexist == false )) {
                  // only albums for now
                  // if (strcmp(stack[recnr].type_of_media,"ALBUM")==0) {
                  if (stack[recnr].type_of_media=="ALBUM") {
                    std::string showtext = stack[recnr].feed_showtxt;
                    sqll = "insert into mythtvcontroller.tidalcontentplaylist (playlistname,paththumb,playlistid,release_date,artistid, play_count, nr_of_songs, lastplayed, id) values (";
                    sqll = sqll + "'";
                    sqll = sqll + escapeSingleQuotesOss(stack[recnr].feed_showtxt);                 // playlist name
                    sqll = sqll + "','";
                    sqll = sqll + stack[recnr].feed_gfx_url;                 // cover
                    sqll = sqll + "','";
                    sqll = sqll + stack[recnr].playlistid;                   // playlist id 0
                    sqll = sqll + "','";
                    sqll = sqll + stack[recnr].feed_release_date;            // dato
                    sqll = sqll + "','";
                    sqll = sqll + stack[recnr].feed_artist;
                    sqll = sqll + "',0,'";
                    sqll = sqll + std::to_string(stack[recnr].numberOfTracks);               // number of songs
                    sqll = sqll + "',0";      // lastplayed
                    sqll = sqll + ",0)";
                    if (mysql_query(conn,sqll.c_str())!=0) {
                      write_logfile(logfile,(char *) "mysql create insert error (insert into mythtvcontroller.tidalcontentplaylist).");
                      fprintf(stdout,"Error SQL : %s\n",sqll.c_str());
                    }
                    mysql_store_result(conn);

                    // create artist if not exist
                    if (last_artist!=stack[recnr].feed_artist.c_str()) {
                      sqll = "insert into mythtvcontroller.tidalcontentartist (artistname,paththumb,artistid,id) values (";
                      sqll = sqll + "'";
                      sqll = sqll + stack[recnr].feed_artist;
                      sqll = sqll + "','none','";
                      sqll = sqll + stack[recnr].feed_artist;
                      sqll = sqll + "',0)";
                      if (mysql_query(conn,sqll.c_str())!=0) {
                        write_logfile(logfile,(char *) "mysql create insert error (insert into mythtvcontroller.tidalcontentartist).");
                      }
                      last_artist=stack[recnr].feed_artist;
                      mysql_store_result(conn);
                    }
                    stack[recnr].feed_artist="";                   // reset to get data again else it will ignore it.
                    // printf("Tidal downloading album id: %20s  \n",stack[recnr].playlistid.c_str());
                    logdata="TIDAL Update playlist id ";
                    logdata=logdata + stack[recnr].playlistid;
                    write_logfile(logfile,(char *) logdata.c_str());
                  }
                  created_playlist++;
                }
                
                // used to show progress in tidal editor
                show_update_process_string=stack[recnr].feed_showtxt;
                show_update_process_artist=stack[recnr].feed_artist;
                recnr++;
              }
              // restore antal
              antalplaylists=create_new_record_antal;
            }
          }
          catch (...) {
            printf("Error process rss file.\n");
          }
        }
      }
    } else {
      write_logfile(logfile,(char *) "Tidal return http code 404/401.");
    }
  }
  // sample
  //get_users_album("012345");
  if (create_new_record_antal==0) write_logfile(logfile,(char *) "Tidal can not download artist json file.");
  return(create_new_record_antal);
}


// ****************************************************************************************
//
//  get artist cover image
//  
// ****************************************************************************************

std::string tidal_class::get_artist_cover_image(char *albumid) {
  std::string userfilename;
  FILE *userfile;
  std::string auth_kode;
  std::string response_string;
  std::string url;
  std::string curlstr;
  FILE * stream;
  const int max_buffer = 256;
  char buffer[max_buffer];
  std::string data;
  char post_playlist_data[4096];
  int httpCode=0;
  int error;
  CURLcode res;
  struct curl_slist *header = NULL;
  char *devid=NULL;
  usleep(600000); // sleep 0,6 seconds to avoid api limit error
  // test code with libcurl
  auth_kode="Authorization: Bearer ";
  auth_kode=auth_kode + tidaltoken;
  curl_global_init(CURL_GLOBAL_ALL);
  CURL *curl = curl_easy_init();
  if ((curl) && (strlen(auth_kode.c_str())>0)) {
    header = curl_slist_append(header, auth_kode.c_str());
    header = curl_slist_append(header, "Content-Type: application/vnd.tidal.v1+json");

    url="https://openapi.tidal.com/v2/albums/";
    url=url + albumid;
    url=url + "/relationships/coverArt?countryCode=US&include=coverArt";

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    // ask libcurl to use TLS version 1.3 or later
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_file_write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
    //curl_easy_setopt(curl, CURLOPT_DEBUGFUNCTION, my_trace);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);                                    // enable stdio echo
    curl_easy_setopt(curl, CURLOPT_HEADER, 1L);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
    curl_easy_setopt(curl, CURLOPT_POST, 0);
    // set type post/put
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");
    
    userfile=fopen("tidal_album_cover.txt","w");
    if (userfile) {
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
      res = curl_easy_perform(curl);
      fclose(userfile);
    }
    
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
  }
  // always cleanup
  curl_easy_cleanup(curl);
  curl_global_cleanup();
   
  
  auth_kode = " -H 'Authorization: Bearer ";
  auth_kode = auth_kode + tidaltoken;
  auth_kode = auth_kode + "'";
  url="curl -s -X GET 'https://openapi.tidal.com/v2/albums/";
  url=url + albumid;
  url=url + "/relationships/coverArt?countryCode=US&include=coverArt'";
  userfilename = localuserhomedir;
  // userfilename = userfilename + "/";
  userfilename = userfilename + "/tidal_stuf/";
  userfilename = userfilename + "tidal_gfx/";

  userfilename = userfilename + "tidal_album_cover_";
  userfilename = userfilename + albumid;
  userfilename = userfilename + ".json";
  curlstr=url;
  curlstr=curlstr + " -H 'accept: application/vnd.api+json' ";
  curlstr=curlstr + auth_kode;
  curlstr=curlstr + " > ";
  curlstr=curlstr + userfilename;
  if (!(file_exists(userfilename))) {
    error=system(curlstr.c_str());
  }
    
  userfilename = localuserhomedir;
  // userfilename = userfilename + "/";
  userfilename = userfilename + "/tidal_stuf/";
  userfilename = userfilename + "tidal_gfx/";
  userfilename = userfilename + "tidal_album_cover_";
  userfilename = userfilename + albumid;
  userfilename = userfilename + ".json";
  
  curlstr="grep -o 'https://[^\"]*' ";
  curlstr = curlstr + userfilename;
  // get filename for cover image in 320*320 there is multi sizes you can select to use.
  curlstr = curlstr + "| tail -n 3 | head -n 1";
  stream = popen(curlstr.c_str(), "r");
  if (stream) {
    while (!feof(stream))
      if (fgets(buffer, max_buffer, stream) != NULL) data.append(buffer);
    pclose(stream);
  }
  // remove newline from string
  data.erase(std::remove(data.begin(), data.end(), '\n'), data.end());
  return(data);
}



// ****************************************************************************************
//
// save the refresh token in used
//
// ****************************************************************************************

void tidal_class::tidal_set_token(char *token,char *refresh) {
  strcpy(tidaltoken,token);
  strcpy(tidaltoken_refresh,refresh);
}



// ****************************************************************************************
//
// in use in main in function (webupdate_loader_tidal)
// get user id from tidal api
//
// return 0 if fault
// 200 on ok
//
// ****************************************************************************************

int tidal_class::tidal_get_user_id() {
  static const char *userfilename = "tidal_user_id.txt";
  FILE *userfile;
  std::string auth_kode;
  std::string response_string;
  std::string url;
  std::string logdata;
  char post_playlist_data[4096];
  int httpCode=0;
  CURLcode res;
  struct curl_slist *header = NULL;
  char *devid=NULL;
  devid=get_active_device_id();
  if (devid) {
    auth_kode="Authorization: Bearer ";
    auth_kode=auth_kode + tidaltoken;
    url=TIDAL_ME_URL;
    url=url + devid;
    printf("Get user info.\n");
    // use libcurl
    curl_global_init(CURL_GLOBAL_ALL);
    CURL *curl = curl_easy_init();
    if ((curl) && (strlen(auth_kode.c_str())>0)) {
      /* Add a custom header */
      header = curl_slist_append(header, "Accept: application/json");
      header = curl_slist_append(header, "Content-Type: application/json");
      header = curl_slist_append(header, "charsets: utf-8");
      header = curl_slist_append(header, auth_kode.c_str());
      curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
      // ask libcurl to use TLS version 1.3 or later
      curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);
      curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_file_write_data);
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
      curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
      //curl_easy_setopt(curl, CURLOPT_DEBUGFUNCTION, my_trace);
      curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);                                    // enable stdio echo
      curl_easy_setopt(curl, CURLOPT_HEADER, 1L);
      curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
      curl_easy_setopt(curl, CURLOPT_POST, 0);
      // set type post/put
      curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET"); /* !!! */
      userfile=fopen(userfilename,"w");
      if (userfile) {
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
        res = curl_easy_perform(curl);
        fclose(userfile);
      }
      curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
      if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
      }
      // always cleanup
      curl_easy_cleanup(curl);
      curl_global_cleanup();
      if (httpCode == 200) logdata="TIDAL login ok"; else logdata="TIDAL login fault";
      write_logfile(logfile,(char *) logdata.c_str());
      if (httpCode == 200) return(200);
    }
  }
  return(httpCode);
}




// ****************************************************************************************
// test test test (NOT IN USE)
// 1 . auth_device
//
// return -1 if fault
// 200 on ok
//
// ****************************************************************************************

int tidal_class::auth_device_authorization() {
  static const char *userfilename = "tidal_user_id.txt";
  FILE *userfile;
  std::string auth_kode;
  std::string response_string;
  std::string url;
  char post_playlist_data[4096];
  int httpCode=-1;
  CURLcode res;
  struct curl_slist *header = NULL;
  char *devid=NULL;
  sprintf((char *) post_playlist_data,"client_id: client_id&scope: r_usr+w_usr+w_sub");
  devid=get_active_device_id();
  if (devid) {
    auth_kode="Authorization: Bearer ";
    auth_kode=auth_kode + tidaltoken;
    url="https://auth.tidal.com/v1/oauth2/device_authorization";
    url=url + devid;
    printf("auth device\n ");
    // use libcurl
    curl_global_init(CURL_GLOBAL_ALL);
    CURL *curl = curl_easy_init();
    if ((curl) && (strlen(auth_kode.c_str())>0)) {
      /* Add a custom header */
      header = curl_slist_append(header, "Accept: application/json");
      header = curl_slist_append(header, "Content-Type: application/json");
      header = curl_slist_append(header, "charsets: utf-8");
      //header = curl_slist_append(header, auth_kode.c_str());
      curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
      // ask libcurl to use TLS version 1.3 or later
      curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);
      curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_file_write_data);
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
      curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
      //curl_easy_setopt(curl, CURLOPT_DEBUGFUNCTION, my_trace);
      curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);                                    // enable stdio echo
      curl_easy_setopt(curl, CURLOPT_HEADER, 1L);
      curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
      curl_easy_setopt(curl, CURLOPT_POST, 1);
      // data to post
      curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_playlist_data );
      curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, strlen(post_playlist_data));
      // set type post/put
      curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "POST"); /* !!! */
      userfile=fopen(userfilename,"w");
      if (userfile) {
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
        res = curl_easy_perform(curl);
        fclose(userfile);
      }
      curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
      if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
      }
      // always cleanup
      curl_easy_cleanup(curl);
      curl_global_cleanup();
      if (httpCode == 200) {
        return(200);
      }
    }
  }
  return(httpCode);
}




// ****************************************************************************************
//
// clean up number of created
//
// ****************************************************************************************

void tidal_class::clean_tidal_oversigt() {
    startup_loaded=false;
    stack.clear();
    antal=0;
    antalplaylists=0;
    tidal_oversigt_loaded=false;			// set load icon texture again
    tidal_oversigt_loaded_nr=0;
    tidal_oversigt_nowloading=0;
}

// ****************************************************************************************
//
// clean up number of created search result search stack
//
// ****************************************************************************************

void tidal_class::clean_tidal_search_oversigt() {
    startup_loaded=false;
    stack_search.clear();
    antal_search=0;
    antalplaylists_search=0;
    tidal_oversigt_loaded=false;			// set load icon texture again
    tidal_oversigt_loaded_nr=0;
    tidal_oversigt_nowloading=0;
}


// *********************************************************************************************************************************
// Download image
//
// sample call
// tidal_download_image("https://i.scdn.co/image/ab67616d0000b2737bded29598acbe1e2f4b4437","/home/user/image_filename.jpg");
//
// ********************************************************************************************

int tidal_class::tidal_download_image(char *imgurl,char *filename) {
  FILE *file;
  std::string response_string;
  CURLcode res;
  CURL *curl;
  char *base64_code;
  char errbuf[CURL_ERROR_SIZE];
  if (!(file_exists(filename))) {
    curl = curl_easy_init();
    if (curl) {
      curl_easy_setopt(curl, CURLOPT_URL, imgurl);
      // send data to curl_writeFunction_file
      curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
      // ask libcurl to use TLS version 1.3 or later
      curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);
      curl_easy_setopt(curl, CURLOPT_VERBOSE,0L);
      curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, errbuf);
      curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0); // <-- ssl don't forget this
      curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0); // <-- ssl and this
      errbuf[0] = 0;
      try {
        file = fopen(filename, "wb");
        if (file) {
          curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
          // get file
          res = curl_easy_perform(curl);
          fclose(file);
        }
        if(res != CURLE_OK) {
          fprintf(stderr, "%s\n", curl_easy_strerror(res));
        }
      }
      catch (...) {
        printf("Error write file.\n");
      }
      curl_easy_cleanup(curl);
    }
  }
  return(1);
}




// ****************************************************************************************
//
// get loader flag
//
// ****************************************************************************************


bool tidal_class::get_tidal_update_flag() {
  return(tidal_update_loaded_begin);
}


// ****************************************************************************************
//
// set loader flag
//
// ****************************************************************************************


void tidal_class::set_tidal_update_flag(bool flag) {
  tidal_update_loaded_begin=flag;
}


// ****************************************************************************************
//
// Get users playlist NOT in use
// The default view
//
// ****************************************************************************************

int tidal_class::tidal_get_user_playlists(bool force,int startoffset) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  MYSQL_RES *res1;
  MYSQL_ROW row1;
  char *database = (char *) "mythtvcontroller";
  char sql[8192];
  char doget[4096];
  char filename[4096];
  char temptxt[80];
  char downloadfilenamelong[4096];
  int curl_error;
  FILE *json_file;
  char *jons_string;
  struct stat filestatus;
  int file_size;
  char* file_contents;
  json_char* json;
  json_value* value;
  bool playlistexist;
  bool dbexist=false;
  conn = mysql_init(NULL);
  loaded_antal=0;
  unsigned int tidal_playlistantal=0;
  unsigned int tidal_playlistantal_loaded=0;
  bool tidalplaylistloader_done=false;
  try {
    if (conn) {
      if (mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0)) {
         mysql_error(conn);
         //exit(1);
      }
      mysql_query(conn,"set NAMES 'utf8'");
      res = mysql_store_result(conn);
      // test about rss table exist
      mysql_query(conn,"SELECT feedtitle from mythtvcontroller.tidalcontentarticles limit 1");
      res = mysql_store_result(conn);
      if (res) {
        while ((row = mysql_fetch_row(res)) != NULL) {
          dbexist = true;
        }
      }
      // create db
      if (dbexist==false) {
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontent (name varchar(255),paththumb text,playpath varchar(255), playlistid varchar(255) ,id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create db (spotify songs)
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentarticles (name varchar(255),paththumb text,gfxfilename varchar(255),player varchar(255),playlistid varchar(255),artist varchar(255),id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create db (tidal playlists)
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentplaylist (playlistname varchar(255),paththumb text,playlistid varchar(255),release_date DATE,artistid varchar(255) ,play_count bigint, nr_of_songs int, lastplayed datetime ,id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create db (tidal artist table)
        sprintf(sql,"CREATE TABLE IF NOT EXISTS mythtvcontroller.tidalcontentartist (artistname varchar(255),paththumb text,artistid varchar(255),id int NOT NULL AUTO_INCREMENT PRIMARY KEY) ENGINE=MyISAM AUTO_INCREMENT=0 DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
        // create index for playlist
        sprintf(sql,"CREATE UNIQUE INDEX tidalcontent_playpath_IDX USING BTREE ON mythtvcontroller.tidalcontent (playpath)");
        if (mysql_query(conn,sql)!=0) {
          write_logfile(logfile,(char *) "mysql create table error.");
          fprintf(stdout,"SQL : %s\n",sql);
        }
        res = mysql_store_result(conn);
      }
      // download all playlist (name + id) in one big file NOT songs
      // if we have a token
      if (strcmp(tidaltoken,"")!=0) {
        // 50 is the max
        //download_user_playlist(tidaltoken,startoffset);
        while (tidalplaylistloader_done==false) {
          sprintf(doget,"curl -X GET 'https://api.tidal.com/v1/me/playlists?limit=50&offset=%d' -H 'Accept: application/json' -H 'Content-Type: application/json' -H 'Authorization: Bearer %s' > spotify_users_playlist.json",startoffset,tidaltoken);
          curl_error=system(doget);
          if (curl_error!=0) {
            fprintf(stderr,"Curl error get user playlists\n");
            exit(0);
          }
          // hent users playlist from tidal api
          system("cat tidal_users_playlist.json | grep tidal:playlist: | awk {'print substr($0,31,22)'} > tidal_users_playlist.txt");
          // get antal playliste first time (we can only load 50 at time)
          if (tidal_playlistantal_loaded==0) {
            system("cat tidal_users_playlist.json | grep total | tail -1 | awk {'print $3'} > tidal_users_playlist_antal.txt");
            json_file = fopen("spotify_users_playlist_antal.txt", "r");
            fscanf(json_file, "%s", temptxt);
            if (strcmp(temptxt,"")!=0) tidal_oversigt.tidal_playlist_antal = atoi(temptxt);
            else tidal_oversigt.tidal_playlist_antal = 0;
             fclose(json_file);
          }
          stat("spotify_users_playlist.txt", &filestatus);                              // get file info
          file_size = filestatus.st_size;                                               // get filesize
          if (file_size>0) {
            file_contents = (char*) malloc(filestatus.st_size);                           // get some work mem
            json_file = fopen("spotify_users_playlist.txt", "r");
            if (json_file) {
              while(!(feof(json_file))) {
                fscanf(json_file, "%s", file_contents);
                // process playlist id
                tidal_oversigt.tidal_get_playlist(file_contents,force,1);
                tidal_oversigt.clean_tidal_oversigt();
                loaded_antal++;
              }
              fclose(json_file);
            }
            if (file_contents) free(file_contents);                                                          // free memory again
          }
          tidal_playlistantal_loaded+=startoffset;
          // next loop
          // 50 is loaded on each loop until end
          if ((startoffset+50)<tidal_oversigt.tidal_playlist_antal) {
            startoffset+=50;
          } else {
            startoffset=tidal_oversigt.tidal_playlist_antal-startoffset;
          }
          if (tidal_playlistantal_loaded>=tidal_oversigt.tidal_playlist_antal) tidalplaylistloader_done=true;
        }
        if (remove("tidal_users_playlist.txt")!=0) write_logfile(logfile,(char *) "Error remove user playlist file tidal_users_playlist.txt");
        // save data to mysql db
      } else {
          write_logfile(logfile,(char *) "Error downloading user playlist");
          exit(0);
      }
      sprintf(sql,"select playlistname,playlistid from mythtvcontroller.tidalcontentplaylist");
      write_logfile(logfile,(char *) "process playlist ......");
      mysql_query(conn,sql);
      res = mysql_store_result(conn);
      if (res) {
        while ((row = mysql_fetch_row(res)) != NULL) {
          fprintf(stdout,"playlist %-60s Tidalid %-20s \n",row[0],row[1]);
          if (tidal_oversigt.tidal_get_playlist(row[1],force,0)==1) {
            fprintf(stderr,"Error create playlist %s \n",row[1]);
          }
        }
      }
      write_logfile(logfile,(char *) "process tidal playlist done..");
      mysql_close(conn);
    } else {
      write_logfile(logfile,(char *) "No mysql db ..");
    }
  }
  catch (...) {
    write_logfile(logfile,(char *) "Error process playlist");
  }
  return(1);
}

// ****************************************************************************************
//  
// get antal playlists in db callback
//
// ****************************************************************************************



int count_tidal_sqldb_callback(void *data, int argc, char **argv, char **azColName) {  
  for(int i=0; i<argc; i++){
    antalplaylists_temp = atoi(argv[i]);
    printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
  }
  return 0;
}




// ****************************************************************************************
//
// opdate from db first call
//
// ****************************************************************************************

sqlite3 *sqlitedb_obj_tidal;

int tidal_sqldb_callback(void *data, int argc, char **argv, char **azColName) {
  for(int i=0; i<argc; i++){
    if (strcmp(azColName[i],"playlistname")==0) {
      tidal_oversigt.set_tidal_feed_showtxt(argv[i],i);
    }
    if (strcmp(azColName[i],"paththumb")==0) {
      tidal_oversigt.set_tidal_feed_gfx_url(argv[i],i);
    }
    if (strcmp(azColName[i],"playlistid")==0) {
      tidal_oversigt.set_tidal_playlistid(argv[i],i);
    }
    if (strcmp(azColName[i],"release_date")==0) {
      tidal_oversigt.set_tidal_feed_release_date(argv[i],i);
    }
    if (strcmp(azColName[i],"artistid")==0) {
      tidal_oversigt.set_tidal_feed_artistname(argv[i],i);
    }
    printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
  }
  return 0;
}


// ****************************************************************************************
//
// opdate from db first call
//
// ****************************************************************************************

int tidal_class::opdatere_tidal_oversigt(char *refid) {
  char temptxt1[2048];
  char temptxt2[2048];
  char *songstrpointer;
  char sqlselect[2048];
  char tmpfilename[1024];
  char lasttmpfilename[1024];
  char downloadfilename[1024];
  char downloadfilename1[1024];
  char downloadfilenamelong[1024];
  char homedir[1024];
  std::string convertcommand;
  bool rss_update=false;
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  const char *database = (char *) "mythtvcontroller";
  bool online;
  int getart=0;
  bool loadstatus=true;
  bool dbexist=false;
  GLuint texture;
  antal=0;
  char *zErrMsg = 0;
  int rc;
  tidal_oversigt_type new_tidal_record;
  // used by sqllite
  const char *sql = "SELECT playlistname,paththumb,playlistid,release_date,artistid,id from tidalcontentplaylist order by play_count desc";
  const char *sql_antal = "SELECT COUNT(*) from tidalcontentplaylist";
  conn=mysql_init(NULL);
  if (conn) {
    if (mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0)==0) {
      dbexist=false;
    }
    mysql_query(conn,"set NAMES 'utf8'");
    res = mysql_store_result(conn);
    // test about table exist
    mysql_query(conn,"SELECT name from mythtvcontroller.tidalcontentarticles limit 1");
    res = mysql_store_result(conn);
    if (res) {
      dbexist=true;
    }
  }
  // clear old view
  clean_tidal_oversigt();
  strcpy(lasttmpfilename,"");
  if (debugmode & 4) {
    fprintf(stderr,"loading tidal data.\n");
  }
  // find records after type (0 = root, else = refid)
  if (refid == NULL) {
    show_search_result=false;
    if (tidal_all_type_of_playes) sprintf(sqlselect,"select playlistname,paththumb,playlistid,release_date,artistid,id from mythtvcontroller.tidalcontentplaylist group by (playlistname) order by artistid ,play_count desc,artistid,release_date desc,playlistname");
    else sprintf(sqlselect,"select playlistname,paththumb,playlistid,release_date,artistid,id from mythtvcontroller.tidalcontentplaylist where (nr_of_songs > 1) group by (playlistname) order by artistid ,play_count desc,artistid,release_date desc,playlistname");
    getart = 0;
  } else {
    show_search_result=true;  
    sprintf(sqlselect,"select name,p.paththumb,playpath,p.playlistid from mythtvcontroller.tidalcontent t left join mythtvcontroller.tidalcontentplaylist p on t.playlistid = p.playlistid WHERE p.playlistid like '%s' order by t.name",refid);
    getart = 1;
  }
  this->type = getart;					                                                 // husk sql type
  fprintf(stderr,"tidal loader started... \n");
  if (dbexist) {
    //get_antal_rss_feeds_sources(conn);
    mysql_query(conn,"set NAMES 'utf8'");
    res = mysql_store_result(conn);
    if (mysql_query(conn,sqlselect)!=0) {
      fprintf(stderr,"mysql select error for tidal.\n");
      fprintf(stderr,"SQL %s \n",sqlselect);
      write_logfile(logfile,(char *) "mysql select error for tidal.");
    }
    res = mysql_store_result(conn);
    if (res) {
      while (((row = mysql_fetch_row(res)) != NULL) && (antal<5000)) {
        if (antal<5000) {
          new_tidal_record.feed_showtxt="";          	            // show name
          new_tidal_record.feed_name="";		                        // mythtv db feedtitle
          new_tidal_record.feed_desc="";                           // desc
          new_tidal_record.feed_gfx_url="";
          new_tidal_record.feed_release_date="";
          new_tidal_record.playlisturl="";
          new_tidal_record.feed_group_antal=0;
          new_tidal_record.feed_path_antal=0;
          new_tidal_record.textureId=0;
          new_tidal_record.intnr=0; // atoi(row[5]);                               // før 3
          new_tidal_record.nyt=false;
          new_tidal_record.type=0;            
          new_tidal_record.feed_artist=std::string(row[4]);                             // artist
          // top level (load playlist)
          if (getart == tidal_playlisttype ) {
            new_tidal_record.feed_showtxt=std::string(row[0]);
            new_tidal_record.feed_name=std::string(row[0]);
            if (row[1]) {
              if (strncmp(row[1],"http",4)==0) {
                get_webfilename(downloadfilename,row[1]);
                //getuserhomedir(downloadfilenamelong);
                strcpy(downloadfilenamelong,localuserhomedir);
                strcat(downloadfilenamelong,"/");
                strcat(downloadfilenamelong,tidal_gfx_path);
                strcat(downloadfilenamelong,downloadfilename);
                strcat(downloadfilenamelong,".jpg");
                // download file if not exist
                if (!(file_exists(downloadfilenamelong))) {
                  tidal_download_image(row[1],downloadfilenamelong);                // download file
                } else strcpy(downloadfilenamelong,row[1]);                         // no file name
              } else strcpy(downloadfilenamelong,row[1]);                           // NOT url
              new_tidal_record.feed_gfx_url=std::string(downloadfilenamelong);
            }
            new_tidal_record.playlistid=std::string(row[2]);    //
            // convert to -size 320x320 size of org
            convertcommand = "convert -size 320x320 ";
            convertcommand = convertcommand + downloadfilenamelong;
            convertcommand = convertcommand + " ";
            convertcommand = convertcommand + downloadfilenamelong;
            system(convertcommand.c_str());
            antal++;
          }
          // load playlist songs
          if (getart == tidal_songlisttype ) {
            // First create the back button                                             NEED FIX
            /*
            if (antal == 0) {
              strcpy(stack[antal].feed_showtxt,"Back");
              strcpy(stack[antal].playlisturl,"");
              stack[antal].intnr=0;
              antal++;
              if (stack[antal]==NULL) stack[antal]=new (struct tidal_oversigt_type);                  
            }
            */
            new_tidal_record.feed_showtxt=std::string(row[0]);
            new_tidal_record.feed_name=std::string(row[0]);
            new_tidal_record.feed_gfx_url=std::string(row[1]);
            new_tidal_record.type=1;              
            new_tidal_record.playlistid=std::string(row[2]);                              // id is path here
          }
          stack.push_back(new_tidal_record);                                       // add to stack
          stack_search.push_back(new_tidal_record);
        }
      }
      mysql_close(conn);
    } else {
      fprintf(stderr,"No tidal data loaded \n");
    }
    antalplaylists=antal;
    return(antal);
  } else {
    // write_logfile(logfile,(char *) "Failed to update tidal db, can not connect to database.");
      // fprintf(stderr,"Failed to update tidal db, can not connect to database: %s Error: %s\n",dbname,mysql_error(conn));
  }
  
  fprintf(stderr,"Tidal loader done... Antal records %d \n",antalplaylists);
  return(0);
}



// ****************************************************************************************
//
// get songs from playlist (any public user)
// write to spotify_playlist_{spotifyid}.json
// and update db from that file all the songs in playlist
//
// ****************************************************************************************

int tidal_class::tidal_get_playlist(const char *playlist,bool force,bool create_playlistdb) {
  return(0);
}


// ****************************************************************************************
// 
// in use in main line 3580
//  update update result from db from search string
//
// ****************************************************************************************


int tidal_class::opdatere_tidal_oversigt_searchtxt(char *keybuffer,int type) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;
  bool dbexist=true;
  std::string sqlselect="";
  const char *database = (char *) "mythtvcontroller";
  char downloadfilename[1024];
  char downloadfilenamelong[1024];
  std::string convertcommand= "";
  conn=mysql_init(NULL);
  // Connect to database
  if (conn) {
    if (mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0)==0) {
      dbexist=false;
    }
    mysql_query(conn,"set NAMES 'utf8'");
    res = mysql_store_result(conn);
  }
  antal_search=0;
  // clear old view
  clean_tidal_search_oversigt();
  sqlselect=fmt::format("select name,p.paththumb,playpath,p.playlistid,t.id from mythtvcontroller.tidalcontent t left join mythtvcontroller.tidalcontentplaylist p on t.playlistid = p.playlistid WHERE t.name like '%{}%' order by t.name", keybuffer);
  if (dbexist) {
    //get_antal_rss_feeds_sources(conn);
    mysql_query(conn,"set NAMES 'utf8'");
    res = mysql_store_result(conn);
    if (mysql_query(conn,sqlselect.c_str())!=0) {
      fprintf(stderr,"mysql insert error.\n");
      fprintf(stderr,"SQL %s \n",sqlselect.c_str());
    }
    res = mysql_store_result(conn);
    if (res) {
      while (((row = mysql_fetch_row(res)) != NULL) && (antal_search<maxantal)) {
        if (antal_search<maxantal) {
          new_tidal_record.feed_showtxt="";          	            // show name
          new_tidal_record.feed_name="";		                        // mythtv db feedtitle
          new_tidal_record.feed_desc="";                           // desc
          new_tidal_record.feed_gfx_url="";
          new_tidal_record.feed_release_date="";
          new_tidal_record.playlisturl="";
          new_tidal_record.feed_group_antal=0;
          new_tidal_record.feed_path_antal=0;
          new_tidal_record.textureId=0;
          new_tidal_record.intnr=atoi(row[4]);                               // id
          new_tidal_record.nyt=false;
          new_tidal_record.type=0;            
          // top level (load playlist)
          // load playlist songs
          if (row[0]) {
            new_tidal_record.feed_showtxt=std::string(row[0]);
            new_tidal_record.feed_name=std::string(row[0]);
            if (row[1]) new_tidal_record.feed_gfx_url=std::string(row[1]);
            new_tidal_record.type=1;              
            if (row[2]) new_tidal_record.playlistid=std::string(row[2]);                              // id is path here
            // stack.push_back(new_tidal_record);                                             // add to search stack
            stack_search.push_back(new_tidal_record);
            antal_search++;
          }
        }
      }
      mysql_close(conn);
    } else {
      fprintf(stderr,"No tidal data loaded \n");
    }
  }
  this->type=1; // set type songs
  antalplaylists_search=antal_search;
  return(antal_search);
}


// ****************************************************************************************
//
// sub functions for tidal search result
// Used by process_tidal_search_result
//
// ****************************************************************************************


void tidal_class::process_object_tidal_search_result(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.object.length;
  for (x = 0; x < length; x++) {
    // print_depth_shift(depth);
    // fprintf(stderr,"x=%d depth=%d object[%d].name = %s  \n",x,depth, x, value->u.object.values[x].name);
    if (strcmp(value->u.object.values[x].name , "attributes")==0) {      
      tidal_process_attributes=true;
    } else if (strcmp(value->u.object.values[x].name , "id" )==0) {
      tidal_process_id=true;
    } else if (strcmp(value->u.object.values[x].name , "href" )==0) {
      tidal_process_href=true;
    } else if (strcmp(value->u.object.values[x].name , "process_playlist" )==0) {
      tidal_process_playlist=true;
    } else if (strcmp(value->u.object.values[x].name , "resource" )==0) {
      tidal_process_resource=true;
    } else if (strcmp(value->u.object.values[x].name , "imageCover" )==0) {
      tidal_process_imagecover=true;
    } else if (strcmp(value->u.object.values[x].name , "name" )==0) {
      tidal_process_name=true;
    } else if (strcmp(value->u.object.values[x].name , "title" )==0) {
      tidal_process_title=true;
    } else if (strcmp(value->u.object.values[x].name , "id" )==0) {
      tidal_process_id=true;
    } else if (strcmp(value->u.object.values[x].name , "artists" )==0) {
      tidal_process_artist=true;
    } else if (strcmp(value->u.object.values[x].name , "url" )==0) {
      tidal_process_url=true;
    } else if (strcmp(value->u.object.values[x].name , "releaseDate" )==0) {
      tidal_process_releasedate=true;
    } else if (strcmp(value->u.object.values[x].name , "numberOfItems" )==0) {
      tidal_process_numberOfItems=true;
    } else if (strcmp(value->u.object.values[x].name , "popularity" )==0) {
      tidal_process_popularity=true;
    } else if (strcmp(value->u.object.values[x].name , "type" )==0) {
      tidal_process_type=true;
    }
    if (!stopSearch.load()) {
      process_tidal_search_result(value->u.object.values[x].value, depth+1,x);      
    }
  }  
}


// ****************************************************************************************
//
// Used by process_tidal_search_result
//
// ****************************************************************************************


void tidal_class::process_array_tidal_search_result(json_value* value, int depth) {
  int length, x;
  if (value == NULL) {
    return;
  }
  length = value->u.array.length;
  //printf("array found\n");
  // not stop flag
  if (!stopSearch.load()) {
    for (x = 0; x < length; x++) {
      if (stopSearch.load()) break;
      process_tidal_search_result(value->u.array.values[x], depth, x);
    }
  }
}


// ****************************************************************************************
//
// Used by opdatere_tidal_oversigt_searchtxt_online
// Works fine
//
// ****************************************************************************************


int tidal_class::process_tidal_search_result(json_value* value, int depth,int x) {
    char tempname[1024];
    int n;
    int dircreatestatus;
    char downloadfilenamelong[8192];
    char downloadfilename[1024];
    char sql[1024];
    static int iconnr=0;
    MYSQL_RES *res;
    MYSQL_ROW row;
    static int setimg=0;
    static std::string artist_name="";
    static std::string release_date="";
    static std::string playlistname="";
    static std::string playlistid="";
    static std::string playlisturl="";
    static std::string href="";
    static std::string title="";
    static std::string gfxurl="";
    static std::string a_name="";
    static std::string artistid="";
    static int numberOfTracks;

    std::ofstream myfile;
   
    if (value == NULL) return(0);

    // stop flag
    if (stopSearch.load()) {
      printf("Tidal search stopped\n");
      return -1;
    }

    if (value->type != json_object) {
      //print_depth_shift(depth);
    }
    switch (value->type) {
      case json_none:
        //if (debug_json) fprintf(stdout,"none\n");
        break;
      case json_object:
        process_object_tidal_search_result(value, depth+1);
        break;
      case json_array:      
        process_array_tidal_search_result(value, depth+1);
        break;
      case json_integer:
        // fprintf(stderr,"int: %10" PRId64 "\n", value->u.integer);
        if ((depth==7) && (x==3)) numberOfTracks = value->u.integer;
        break;
      case json_double:
        // not in use
        //if (debug_json) fprintf(stdout,"double: %f\n", value->u.dbl);
        break;
      case json_string:        
        // fprintf(stderr," x = %d depth=%d    string: %s\n", x , depth, value->u.string.ptr);
        // 1.
        // process song search result
        if (tidal_oversigt.searchtype==0) {        
          if (tidal_process_attributes) {
            // fprintf(stderr,"%s depth = %d x = %d \n ",value->u.string.ptr ,depth,x);
            tidal_process_attributes=false; 
          }
          if ( tidal_process_id ) {
            tidal_process_id=false;
            if ((depth==4) && (x==0)) {                                                  // old if ((depth==4) && (x==1)) {
              // get artist name
              if (artist_name.size()==0) artist_name = value->u.string.ptr;
            }
          }
          if (tidal_process_numberOfItems) {
            tidal_process_numberOfItems=false;
            if ((depth==7) && (x==4)) {                                      // old if ((depth==7) && (x==11)) {
              numberOfTracks = value->u.integer;
            }
          }
          if (tidal_process_releasedate) {
            tidal_process_releasedate=false;
            if ((depth==7) && (x==6)) {                                  // if ((depth==7) && (x==11)) {
              release_date = value->u.string.ptr;
            }
          }         
          if ( tidal_process_title ) {
            tidal_process_title=false;
            if ((depth==7) && (x==0)) {                            // old if ((depth==7) && (x==12)) {
              playlistname = value->u.string.ptr;
            }
          }
          if (tidal_process_popularity) {
            tidal_process_popularity=false;
          }       
          // save record in vector
          if (tidal_process_type) {
            tidal_process_type=false;
            // process playlists
            if ((depth==12) && (x==0)) {                              // if ((depth==7) && (x==13)) {
              if (playlistname.length()>0) {
                antalplaylists++;
                antal++;
                size_t lastSlash = playlisturl.find_last_of('/');
                // playlistid = (lastSlash != std::string::npos) ? playlisturl.substr(lastSlash + 1) : "";
                new_tidal_record.playlistid=playlistid;
                new_tidal_record.feed_showtxt=playlistname;
                new_tidal_record.feed_name=playlistname;
                new_tidal_record.feed_artist=artist_name;
                new_tidal_record.feed_release_date=release_date;
                new_tidal_record.playlisturl=playlisturl;
                new_tidal_record.type_of_media = "ALBUM";
                new_tidal_record.numberOfTracks=numberOfTracks;
                new_tidal_record.type=0;                                             // album type
                gfxurl=get_artist_cover_image((char *) playlistid.c_str());
                get_webfilename(downloadfilename,(char *) gfxurl.c_str());
                strcpy(downloadfilenamelong,localuserhomedir);
                strcat(downloadfilenamelong,"/tidal_stuf/");
                strcat(downloadfilenamelong,"tidal_gfx/");
                strcat(downloadfilenamelong,playlistid.c_str());
                strcat(downloadfilenamelong,".jpg");
                new_tidal_record.feed_gfx_url=std::string(downloadfilenamelong);
                // download image
                tidal_download_image((char *) gfxurl.c_str(),downloadfilenamelong);
                // update gfx file name
                new_tidal_record.feed_gfx_url=std::string(downloadfilenamelong);
                new_tidal_record.textureId = 0;
                new_tidal_record.type = 2;                                             // playlist type
                // clear for next record
                playlistname = "";
                release_date = "";
                playlisturl = "";
                gfxurl = "";
                setimg = 0;
                playlistid = "";
                // add to stack
                stack_search.push_back(new_tidal_record);
              }
            }
            if ((depth==5) && (x==1)) {
              printf("found type %s\n", value->u.string.ptr);
            }
          }
        }
        // process artist search result
        if (tidal_oversigt.searchtype==1) {
          if ( tidal_process_id ) {
            // playlist id
            if ((depth==5) && (x==0)) {
              playlistid = value->u.string.ptr;
            }
            // artist id
            if ((depth==5) && (x==0)) {
              artistid = value->u.string.ptr;
              printf("Artist id: %s\n", value->u.string.ptr);
            }
          }
          // used for artist search
          if (tidal_process_name) {
            tidal_process_name=false;
            if ((depth==7) && (x==0)) {
              a_name = value->u.string.ptr;
              printf("Artist Name: %s\n", a_name.c_str());
              std::string logfiletext = fmt::format("Tidal search artist '{}' found.",a_name.c_str());
              write_logfile(logfile,(char *) logfiletext.c_str());         // add artist name to logfile
              loading_search_string = a_name;
            }
          }
          if (tidal_process_href) {
            tidal_process_href=false;
            if ((depth==10) && (x==0)) {
              href=value->u.string.ptr;
              printf("Artist href: %s\n", value->u.string.ptr);
            }
            if (href.find("tidal.com") != std::string::npos) {
              new_tidal_record.feed_showtxt=a_name;
              new_tidal_record.feed_name=a_name;
              new_tidal_record.feed_artist=a_name;
              new_tidal_record.playlisturl=href;
              new_tidal_record.type=1;                                             // artist type
              new_tidal_record.feed_gfx_url="";
              // stack_search.push_back(new_tidal_record);
              new_tidal_record.feed_showtxt="";
              new_tidal_record.feed_name="";
              new_tidal_record.feed_artist="";
              new_tidal_record.playlisturl="";
              new_tidal_record.type=0;
              std::string srtist_fname;
              srtist_fname = "Tidal_Search_artist";
              srtist_fname = srtist_fname +artistid + ".txt";
              myfile.open (srtist_fname.c_str());
              myfile << artistid << "\n";
              myfile.close();
              // load aertist playlists
              get_artist_from_file((char *) srtist_fname.c_str(),false,false,true);
              // remove playlists file after process
              std::remove(srtist_fname.c_str());
              artistid="";
            }
          }
        }
        break;
      case json_boolean:
        //if (debug_json) fprintf(stdout,"bool: %d\n", value->u.boolean);
        break;
    }
    if (antal>0) antalplaylists=antal-1; else antalplaylists=0;
    return(1);
}


// ****************************************************************************************
//
// Hent artist navn fra json file
//
// ****************************************************************************************

std::string getArtistName(const std::string& json) {
  constexpr std::string_view tag = "\"name\":\"";
  size_t start = json.find(tag);
  if (start == std::string::npos)
    return "";
  start += tag.size();
  size_t end = json.find('"', start);
  if (end == std::string::npos)
    return "";
  return json.substr(start, end - start);
}


// ****************************************************************************************
//
// used by curl to stop process.
//
// ****************************************************************************************

static int progressCallback(void* userdata,curl_off_t, curl_off_t,curl_off_t, curl_off_t) {
    auto* stop = static_cast<std::atomic<bool>*>(userdata);
    return stop->load() ? 1 : 0;
}


// ****************************************************************************************
//
// Tidal search online and process file
//
// ****************************************************************************************

int tidal_class::opdatere_tidal_oversigt_searchtxt_online(char *keybuffer,int type) {
  char *database = (char *) "mythtvcontroller";
  std::string userfilename="tidal_search_result.json";
  FILE *userfile;
  std::string auth_kode;
  std::string response_string;
  std::string url;
  int error=0;
  char post_playlist_data[4096];
  int httpCode=0;
  CURLcode res;
  struct curl_slist *header = NULL;
  char *devid=NULL;
  std::string searchbuffer;
  FILE *json_file;
  char *jons_string;
  struct stat filestatus;
  long file_size;  
  char* file_contents;
  json_char* json;
  json_value* value;
  MYSQL *conn;
  MYSQL_RES *mysql_res;
  MYSQL_ROW mysql_row;
  search_loaded=false;
  int n=0;
  auth_kode="Authorization: Bearer ";
  auth_kode=auth_kode + tidaltoken;
  searchbuffer="";
  while(n<strlen(keybuffer)) {
    if ((keybuffer[n]!=' ') && (keybuffer[n]!='\n')) searchbuffer=searchbuffer+keybuffer[n];
    else searchbuffer=searchbuffer+"%20";
    n++;
  }
  // 1 = artist, 2 = track
  
  switch (type) {
    case 0:
      /*
      url=TIDAL_SEARCHRESULTS_URL;
      url = url + searchbuffer;
      url=url + "?countryCode=US&explicitFilter=include%2C%20exclude&include=albums";
      */
      url = "https://openapi.tidal.com/v2/searchResults";
      url = url + "?filter%5Bquery%5D=";
      url = url + searchbuffer;
      url = url + "&countryCode=US";
      url = url + "&explicitFilter=INCLUDE";
      url = url + "&include=albums";
      break;
    case 1:
      /*
      url=TIDAL_SEARCHRESULTS_URL;
      url = url + searchbuffer;
      url=url + "?countryCode=US&explicitFilter=include%2C%20exclude&include=artists";
      */
      url = "https://openapi.tidal.com/v2/searchResults";
      url = url + "?filter%5Bquery%5D=";
      url = url + searchbuffer;
      url = url + "&countryCode=US";
      url = url + "&explicitFilter=INCLUDE";
      url = url + "&include=artists";
      break;
    case 2:
      /*
      url=TIDAL_SEARCHRESULTS_URL;
      url = url + searchbuffer;
      url=url + "?countryCode=US&explicitFilter=include%2C%20exclude&include=tracks";
      */
      url = "https://openapi.tidal.com/v2/searchResults";
      url = url + "?filter%5Bquery%5D=";
      url = url + searchbuffer;
      url = url + "&countryCode=US";
      url = url + "&explicitFilter=INCLUDE";
      url = url + "&include=tracks";
      break;
    default:
      /*
      url=TIDAL_SEARCHRESULTS_URL;
      url = url + searchbuffer;
      url=url + "?countryCode=US&explicitFilter=include%2C%20exclude&include=artists";
      */
      url = "https://openapi.tidal.com/v2/searchResults";
      url = url + "?filter%5Bquery%5D=";
      url = url + searchbuffer;
      url = url + "&countryCode=US";
      url = url + "&explicitFilter=INCLUDE";
      url = url + "&include=artists";
      break;
  }

  // use libcurl
  curl_global_init(CURL_GLOBAL_ALL);
  CURL *curl = curl_easy_init();
  if ((curl) && (strlen(auth_kode.c_str())>0)) {
    header = curl_slist_append(header, auth_kode.c_str());
    header = curl_slist_append(header, "Content-Type: application/vnd.tidal.v1+json");
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    // ask libcurl to use TLS version 1.3 or later
    // curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);

    // used to stop curl call
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, progressCallback);             // if break call progressCallback function.
    curl_easy_setopt(curl, CURLOPT_XFERINFODATA, &stopSearch);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_file_write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);                                    // enable stdio echo
    curl_easy_setopt(curl, CURLOPT_HEADER, 0L);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
    curl_easy_setopt(curl, CURLOPT_POST, 0);                                        // GET
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");
    // we tell libcurl to follow redirection
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    userfile=fopen(userfilename.c_str(),"w");
    if (userfile) {
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, userfile);
      res = curl_easy_perform(curl);
      fclose(userfile);
    }
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
    }
    std::cout << "libcurl Response: " << response_string << std::endl;
    // always cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    error=0;
  } else error=1;
  // if no error we have json file have the search result
  if (error==0) {
    stat("tidal_search_result.json", &filestatus);                                  // get file info
    file_size = filestatus.st_size;                                                 // get filesize
    if (file_size>0) {
      file_contents = (char*) malloc(filestatus.st_size);                           // get some work mem
      json_file = fopen("tidal_search_result.json", "r");
      if (json_file) {
        while(!(feof(json_file))) {
          fread(file_contents,file_size,1,json_file);
        }
        fclose(json_file);
      }
      json = (json_char*) file_contents;
      try {
        value = json_parse(file_contents,file_size);                                  // parser create value obj
        antal=-1;                                                                     // reset antal  
        antalplaylists=0;
        process_tidal_search_result(value, 0,0);                                      // process json to stack variable
        if (file_contents) free(file_contents);                                       // free memory again
        json_value_free(value);                                                       // json clean up
        texture_loaded = false;                                                       // set load flag
        // stack is ready
        // the array is ready
        /*
        conn=mysql_init(NULL);
        if (conn) {
          mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
          mysql_query(conn,"set NAMES 'utf8'");
          mysql_res = mysql_store_result(conn);        
          // create records if needed

          mysql_close(conn);
        }
        */
      } catch (...) {
        write_logfile(logfile,(char *) "error process json file.");
      }

    }
  } else write_logfile(logfile,(char *) "Libcurl error : https://openapi.tidal.com/search");
  search_loaded=true;
  // loading_search_string="";
  if (antal==-1) return(-1); else return(httpCode);
}



// ****************************************************************************************
//
// update playcount in db
//
// ****************************************************************************************

int tidal_class::update_playlist_playcount(const char *playid) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;  
  std::string sqlstring;
  const char *database = (char *) "mythtvcontroller";
  conn=mysql_init(NULL);
  if (conn) {
    if (mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0)==0) {
      fprintf(stderr,"Failed to connect to database: %s Error: %s\n",database,mysql_error(conn));
      return(0);
    }
    mysql_query(conn,"set NAMES 'utf8'");
    sqlstring=fmt::format("update mythtvcontroller.tidalcontentplaylist set play_count=play_count+1, lastplayed=now() where playlistid='{}'",playid);
    if (mysql_query(conn,sqlstring.c_str())==0) {
      res = mysql_store_result(conn);
      mysql_free_result(res);
    }

    mysql_close(conn);
  }
  return(1);
}


// ****************************************************************************************
//
// update playcount in db (songs)
//
// ****************************************************************************************

int tidal_class::update_song_playcount(const char *playpath) {
  MYSQL *conn;
  MYSQL_RES *res;
  MYSQL_ROW row;  
  std::string sqlstring;
  const char *database = (char *) "mythtvcontroller";
  conn=mysql_init(NULL);
  if (conn) {
    if (mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0)==0) {
      fprintf(stderr,"Failed to connect to database: %s Error: %s\n",database,mysql_error(conn));
      return(0);
    }
    mysql_query(conn,"set NAMES 'utf8'");
    sqlstring=fmt::format("update mythtvcontroller.tidalcontent set play_count=play_count+1 where playpath='{}'", playpath);
    if (mysql_query(conn,sqlstring.c_str())==0) {
      res = mysql_store_result(conn);
      mysql_free_result(res);
    }
    mysql_close(conn);
  }
  return(1);
}



// ****************************************************************************************
//
// play next song
//
// ****************************************************************************************

int tidal_class::tidal_next_play() {
  int result;  
  std::string logstring;
  if (tidal_aktiv_song_nr<tidal_aktiv_song_antal) {
    tidal_aktiv_song_nr++;
    tidal_pause_play();
    if (tidal_aktiv_song.size()>0) {
      if (tidal_aktiv_song[tidal_aktiv_song_nr].playurl!="") {
        result = sndsystem->setStreamBufferSize(fmodbuffersize, FMOD_TIMEUNIT_RAWBYTES);  
        result = sndsystem->createSound(tidal_aktiv_song[tidal_aktiv_song_nr].playurl.c_str(), FMOD_DEFAULT | FMOD_2D | FMOD_CREATESTREAM  , 0, &sound);
        result==FMOD_OK;
        if (result==FMOD_OK) {
          if (sound) {
            result = sndsystem->playSound(sound,NULL, false, &channel);
            set_tidal_playing_flag(true);
            update_song_playcount(tidal_aktiv_song[tidal_aktiv_song_nr].playurl.c_str());
            // tidal_playingnr=tidal_aktiv_song_nr;
          }
          if (sndsystem) channel->setVolume(configsoundvolume);                                        // set play volume from configfile          
          logstring="Tidal play song : ";
          logstring = logstring + tidal_aktiv_song[tidal_aktiv_song_nr].playurl.c_str();
          write_logfile(logfile,(char *) logstring.c_str());
          return(1);
        }
      }
    }
  }
  return(0);
}

// ****************************************************************************************
//
// play last songs
//
// ****************************************************************************************

int tidal_class::tidal_last_play() {
  int result;
  std::string logstring;
  if (tidal_aktiv_song_nr>0) {
    tidal_aktiv_song_nr--;
    tidal_pause_play();
    result = sndsystem->setStreamBufferSize(fmodbuffersize, FMOD_TIMEUNIT_RAWBYTES);  
    result = sndsystem->createSound(tidal_aktiv_song[tidal_aktiv_song_nr].playurl.c_str(), FMOD_DEFAULT | FMOD_2D | FMOD_CREATESTREAM  , 0, &sound);
    if (result==FMOD_OK) {
      if (sound) {
        result = sndsystem->playSound(sound,NULL, false, &channel);
        set_tidal_playing_flag(true);
        update_song_playcount(tidal_aktiv_song[tidal_aktiv_song_nr].playurl.c_str());
        // tidal_playingnr=tidal_aktiv_song_nr;
      }
      if (sndsystem) channel->setVolume(configsoundvolume);                                        // set play volume from configfile          
      logstring="Tidal play song : ";
      logstring = logstring + tidal_aktiv_song[tidal_aktiv_song_nr].playurl;
      write_logfile(logfile,(char *) logstring.c_str());
    }
  }
  return(1);
}


// ****************************************************************************************
//
//
//
// ****************************************************************************************

int tidal_class::tidal_resume_play() {
  return(1);
}

// ****************************************************************************************
//
// get name
//
// ****************************************************************************************



const char *tidal_class::get_tidal_name(int nr) {
  if (nr < stack.size()) return (stack[nr].feed_name.c_str()); else return (NULL);
}


// ****************************************************************************************
//
// return playlist id
//
// ****************************************************************************************


const char *tidal_class::get_tidal_playlistid(int nr) {
  if (nr < stack.size()) return (stack[nr].playlistid.c_str()); else return (NULL);
}



// ****************************************************************************************
//
// return playlist id
//
// ****************************************************************************************


const char *tidal_class::get_tidal_search_playlistid(int nr) {  
  if (nr < stack_search.size()) return (stack_search[nr].playlistid.c_str()); else return (NULL);
}

// ****************************************************************************************
//
// return play status
//
// ****************************************************************************************

bool tidal_class::get_tidal_playing_flag() {
  return(tidal_is_playing);
}

// ****************************************************************************************
//
// set play status
//
// ****************************************************************************************

void tidal_class::set_tidal_playing_flag(bool flag) {
  tidal_is_playing=flag;  
}


// *********************************************************************************************************
//
// convert m4a files to flac then fmod can play it (no tread)
//
// *********************************************************************************************************

// sub function to capitalize first letter in string

void capitalizeFirst(std::string& str) {
  if (!str.empty()) str[0] = std::toupper(str[0]);
}


void tidal_class::convert_m4a_to_flac(char *path,int tidalknapnr) {
  DIR *dir;
  struct dirent *ent;
  std::string temptxt;
  std::string dirtocheck;
  std::string filename;
  std::size_t found;
  std::string checkfilexist_name;
  std::filesystem::path dir_files;
  std::vector<std::string> files;
  std::string playlist_id;
  std::string sql1;
  std::string dbfilename;
  char sql[8192];
  char *database = (char *) "mythtvcontroller";
  MYSQL *conn;
  MYSQL_RES *mysql_res;
  MYSQL_ROW mysql_row;
  int i = 0;
  int error;
  struct dirent *ep;
  FILE *fp;
  bool dir_found=false;
  conn=mysql_init(NULL);
  mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
  dirtocheck=tidal_download_home + (char *) path;
  // first check if it have dirs that have m4a files check 4 dirs
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD1/";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ent = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ent->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD1/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD2/";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ent = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ent->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD2/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD3/";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ent = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ent->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD3/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD4/";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ep = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ep->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD4/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);    
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD5";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ep = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ep->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD5/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD6";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ep = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ep->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD6/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD7";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ep = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ep->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD7/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD8";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ep = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ep->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD8/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  temptxt = dirtocheck;
  temptxt = temptxt + "/CD9";
  if ((dir = opendir (temptxt.c_str())) != NULL) {
    while (((ep = readdir (dir)) != NULL)) {
      dir_found=true;
      filename=ep->d_name;
      if ((filename.find(".m4a") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
        dir_files=filename;
        dbfilename= "CD9/" + dir_files.stem().string();
        files.push_back(dbfilename);
      }
    }
    if (dir) closedir (dir);
  }
  // normal no subdirs
  if (dir_found == false) {
    dir = opendir (dirtocheck.c_str());
    if (dir != NULL) {
      while (ep = readdir (dir)) {
        filename=ep->d_name;
        dir_files=filename;
        if ((filename.find(".flac") != std::string::npos) || (filename.find(".flac") != std::string::npos)) {
          dbfilename= dir_files.stem().string();
          files.push_back(dbfilename);  
        }
      }
      if (dir) closedir (dir);
    }
  }
  std::size_t pos = dirtocheck.find_last_of("/");
  playlist_id = dirtocheck.substr(pos + 1);
  while(i<files.size()) {
    checkfilexist_name = tidal_download_home;
    checkfilexist_name = checkfilexist_name + (char *) path;
    checkfilexist_name = checkfilexist_name + "/";
    checkfilexist_name = checkfilexist_name + files[i];
    checkfilexist_name = checkfilexist_name + ".wav";
    if (!(file_exists(checkfilexist_name.c_str()))) {
      /*
      temptxt = "ffmpeg -y -i \"";
      temptxt = temptxt + tidal_download_home;
      temptxt = temptxt + (char *) path;
      temptxt = temptxt + "/";
      temptxt = temptxt + files[i];
      temptxt = temptxt + ".m4a\" \"";
      temptxt = temptxt + tidal_download_home;
      temptxt = temptxt + (char *) path;
      temptxt = temptxt + "/";      
      temptxt = temptxt + files[i];
      temptxt = temptxt + ".wav\"";
      error=system(temptxt.c_str());
      if (error!=0) {
        write_logfile(logfile,(char *) "Tidal error: can not convert m4a files to wav.");
      }
      */
    }
    // store in db
    error=0;
    if ((conn) && (error==0)) {
      mysql_query(conn,"set NAMES 'utf8'");
      mysql_res = mysql_store_result(conn);
      checkfilexist_name = tidal_download_home;
      checkfilexist_name = checkfilexist_name + (char *) path;
      checkfilexist_name = checkfilexist_name + "/";
      checkfilexist_name = checkfilexist_name + files[i];
      checkfilexist_name = checkfilexist_name + ".flac";
      // create records if needed

      std::cout << " Update tidal db " << "\n";


      sql1="insert into mythtvcontroller.tidalcontent (name, paththumb, playpath, playlistid, play_count, id) values (\"" + files[i] + "\",\"\",\"" + checkfilexist_name + "\"," + "\"" + playlist_id + + "\"" + "," + "0,0)";
      printf("add record to tidal db sql %s \n",sql1.c_str());
      if (conn) {
        if (mysql_query(conn,sql1.c_str())!=0) {
          write_logfile(logfile,(char *) "mysql create table error. (tidalcontent)");
          printf("error sql %s \n",sql1.c_str());
          // exit by error
          exit(1);
        }
        mysql_res=mysql_store_result(conn);
      }
    }
    i++;
  }
  // new record from search do not exist in db then create it here.
  if (do_show_tidal_search_oversigt) {
    // convert name first char to upper case    
    std::string feed_name = (stack_search[tidalknapnr].feed_name);
    capitalizeFirst(feed_name);
    std::string feed_artist = (stack_search[tidalknapnr].feed_artist);
    capitalizeFirst(feed_artist);
    std::string sql2=fmt::format("insert into mythtvcontroller.tidalcontentplaylist (playlistid, playlistname, paththumb, release_date, artistid, play_count, nr_of_songs,lastplayed, id) values ('{}', '{}', '{}', now(), '{}', 1, '{}', now(), 0)",stack_search[tidalknapnr].playlistid, feed_name, stack_search[tidalknapnr].feed_gfx_url, feed_artist, i-1);
    if (conn) {
      if (mysql_query(conn,sql2.c_str())!=0) {
        write_logfile(logfile,(char *) "mysql create table error. (tidalcontentplaylist)");
        printf("error sql %s \n",sql2.c_str());
        // exit by error
        exit(1);
      }
      mysql_res=mysql_store_result(conn);
      stack.push_back(stack_search.at(tidalknapnr));
    }
  }  
  if (conn) mysql_close(conn);
}


std::string exec(const char* cmd) {
  char buffer[128];
  std::string result = "";
  FILE* pipe = popen(cmd, "r");
  if (!pipe) throw std::runtime_error("popen() failed!");
  try {
    while (fgets(buffer, sizeof buffer, pipe) != NULL) {
      result += buffer;
    }
  } catch (...) {
    pclose(pipe);
    throw;
  }
  pclose(pipe);
  return result;
}



// **************************************************************************************
//
// downloader
//
// **************************************************************************************

extern char **environ;

int run_tidal_dl(const std::string& playlist_song) {
  pid_t pid;
  int status = 0;
  if (tidal_oversigt.tiddl_path=="") {
    tidal_oversigt.tiddl_path=exec("/bin/find ~/ -perm -g=x -type f -name tiddl");
    if (tidal_oversigt.tiddl_path=="") {
      perror("tiddl is not installed/found.");
      write_logfile(logfile,(char *) "tiddl is not installed/found.");
    }
  }
  std::string url = "https://listen.tidal.com/album/" + playlist_song;
  std::string cmd = localuserhomedir;
  cmd = cmd + tidal_oversigt.tiddl_path;
  cmd = cmd + " download url ";
  cmd = cmd + url;
  if (file_exists("/bin/gnome-terminal")) {
    char* argv[] = {
        (char*)"/bin/gnome-terminal",
        (char*)"--wait",
        (char*)"-t",
        (char*)"tidal",
        (char*)"--",
        (char*)"bash",
        (char*)"-c",
        (char*)cmd.c_str(),
        nullptr
      };
      if (posix_spawn(&pid, "/bin/gnome-terminal",nullptr, nullptr, argv, environ) != 0) {
        perror("posix_spawn failed");
        return -1;
      }
  } else {
    std::string homedir;
    homedir = localuserhomedir;
    homedir = homedir + ".venvs/tiddl/bin/tiddl";
    char* argv[] = {
        (char*)homedir.c_str(),        
        (char*)"download url",
        (char*)url.c_str(),
        nullptr
      };
      if (posix_spawn(&pid,homedir.c_str(),nullptr, nullptr, argv, environ) != 0) {
        perror("posix_spawn failed");
        return -1;
      }
  }
  if (waitpid(pid, &status, 0) == -1) {
      perror("waitpid failed");
      return -1;
  }
  return(1);
}

// ****************************************************************************************
//
// Play functios track.
//
// ****************************************************************************************

/*
eks

/bin/curl -v 'https://listen.tidal.com/us/album/315509960/track/315509961' -H 'Authorization: Bearer eyJraWQi....'
// sample
https://tidal.com/browse/playlist/1b087082-ab54-4e7d-a0d3-b1cf1cf18ebc

*/

// ************************************************************************************************
//
// start play first song in playlist and download the rest and update the db. (in use)
//
// ************************************************************************************************

int tidal_class::tidal_play_now_album(char *playlist_song,int tidalknapnr,bool now) {
  DIR *dir;
  struct dirent *ent;
  std::string temptxt;
  std::string temptxt1;
  // std::string convcommand;
  std::string songpathtoplay;
  std::string destfilename_to_check;
  std::string playfile;
  std::vector <std::string> dir_file_array;
  std::string filename;
  std::string sqlstring;
  std::string ffilename;
  std::string sql_artist;
  std::string artistname;
  tidal_active_play_info_type new_playlist_element;
  int error=0;
  std::string sysstring;
  int result;
  int entry = 0;
  char sql[4096];
  int recnr;
  char *database = (char *) "mythtvcontroller";  
  std::size_t found;
  int entryindir=0;
  MYSQL *conn;
  MYSQL_RES *mysql_res;
  MYSQL_ROW mysql_row;
  bool skip_download_of_files = false;
  bool swap=true;
  std::string output;
  // download stuf to be played if not downloaded before
  // check if exist
  clear_tidal_aktiv_songlist();
  tidal_playingnr=tidalknapnr;

  tidal_aktiv_song.clear();

  conn=mysql_init(NULL);
  mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
  // check playlist exist in db
  sqlstring = "select name,playpath,playlistid from tidalcontent where playlistid like ";
  sqlstring = sqlstring + stack[tidalknapnr].playlistid;
  if (mysql_query(conn,sqlstring.c_str())!=0) {
    write_logfile(logfile,(char *) "mysql select table error.");
    fprintf(stdout,"ERROR SQL : %s\n",sql);
  }
  mysql_res = mysql_store_result(conn);
  if (mysql_res) {
    std::string playpath="";
    while (((mysql_row = mysql_fetch_row(mysql_res)) != NULL)) {
      playpath=localuserhomedir;
      playpath=playpath + "/Music/tiddl/";
      playpath= playpath + stack[tidalknapnr].feed_artist;
      playpath= playpath + "/";
      playpath = playpath + stack[tidalknapnr].playlistid;
      if (file_exists(playpath.c_str())) skip_download_of_files=true;
    }
  }
  // if db load the files to play and be happy
  if (skip_download_of_files) {
    sqlstring = "select playlistname,paththumb,playlistid,release_date,artistid from tidalcontentplaylist where playlistid like ";
    sqlstring = sqlstring + stack[tidalknapnr].playlistid;
    if (mysql_query(conn,sqlstring.c_str())!=0) {
      write_logfile(logfile,(char *) "mysql select table error.");
      fprintf(stdout,"ERROR SQL : %s\n",sql);
    }
    // set artist name + cover image path on disk
    mysql_res = mysql_store_result(conn);
    if (mysql_res) {
      while (((mysql_row = mysql_fetch_row(mysql_res)) != NULL)) {
        new_playlist_element.artist_name=std::string(mysql_row[4]);
        new_playlist_element.cover_image_url=std::string(mysql_row[1]);
        artistname=std::string(mysql_row[4]);
      }
    }
    recnr=0;
    // get playlist from db
    sqlstring = "select name,playpath,tidalcontent.playlistid,tidalcontentplaylist.paththumb,release_date from mythtvcontroller.tidalcontent , mythtvcontroller.tidalcontentplaylist where tidalcontentplaylist.playlistid=tidalcontent.playlistid and tidalcontentplaylist.playlistid like ";
    sqlstring = sqlstring + stack[tidalknapnr].playlistid;
    sqlstring = sqlstring + " order by name";
    if (mysql_query(conn,sqlstring.c_str())!=0) {
      write_logfile(logfile,(char *) "mysql select table error.");
      fprintf(stdout,"ERROR SQL : %s\n",sql);
    }
    // get playlist from db
    tidal_aktiv_song_antal=0;
    mysql_res = mysql_store_result(conn);
    if (mysql_res) {      
      while (((mysql_row = mysql_fetch_row(mysql_res)) != NULL)) {
        if (recnr>=0) {
          // new code for vector
          new_playlist_element.artist_name=artistname;
          new_playlist_element.cover_image_url=std::string(mysql_row[3]);
          new_playlist_element.song_name=std::string(mysql_row[0]);
          new_playlist_element.playlistid=std::string(mysql_row[2]);
          new_playlist_element.playurl=std::string(mysql_row[1]);
          new_playlist_element.release_date=std::string(mysql_row[4]);
          tidal_aktiv_song.push_back(new_playlist_element);
        }
        recnr++;
        tidal_aktiv_song_antal++;
      }
      strcpy(overview_show_band_name , "");
      if (tidal_aktiv_song_antal>0) tidal_aktiv_song_antal--;
      aktiv_song_tidal_icon = stack[tidalknapnr].textureId;
      tidal_aktiv_song_nr=0;
      if (sound) sound->release();                                                                                      // stop last played
      if (tidal_aktiv_song.size()>0) {
        if ( file_exists(tidal_aktiv_song[0].playurl.c_str()) == true ) {
          result = sndsystem->setStreamBufferSize(fmodbuffersize, FMOD_TIMEUNIT_RAWBYTES);  
          // start play first song
          result = sndsystem->createSound(tidal_aktiv_song[0].playurl.c_str(), FMOD_DEFAULT | FMOD_2D | FMOD_CREATESTREAM  , 0, &sound);
          if (result==FMOD_OK) {
            if (sound) result = sndsystem->playSound(sound,NULL, false, &channel);
            if (sndsystem) channel->setVolume(configsoundvolume);                                                         // set play volume from configfile
            //update play count in db
            sqlstring = fmt::format("update mythtvcontroller.tidalcontent set play_count=play_count+1 where playlistid={} and playpath='{}'",stack[tidalknapnr].playlistid,tidal_aktiv_song[0].playurl.c_str());
            mysql_query(conn,sqlstring.c_str());
            mysql_res = mysql_store_result(conn);
          }
        }
      }
    }
  }
  // No not happy
  // we have to download all the songs
  //
  if ( skip_download_of_files == false ) {
    error = 0;
    temptxt = tidal_download_home;
    temptxt = temptxt + stack[tidalknapnr].feed_artist;
    temptxt = temptxt + "/";
    temptxt = temptxt + stack[tidalknapnr].playlistid;
    printf("Trying to open directory: %s\n", temptxt.c_str());
    if ((dir = opendir (temptxt.c_str())) != NULL) {
      while (((ent = readdir (dir)) != NULL) && (found==false)) {
        std::filesystem::path filepath(ent->d_name);
        std::string extension = filepath.extension().string();
        // Lav endelsen om til små bogstaver
        std::transform(
            extension.begin(),
            extension.end(),
            extension.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::tolower(c));
            }
        );
        if (extension == ".flac") skip_download_of_files=true;
      }
    }
    if (!(skip_download_of_files)) {
      if (file_exists("/bin/gnome-terminal")) {
        sysstring="/bin/gnome-terminal --wait -t 'tidal' -- bash -c '/home/hans/.venvs/tiddl/bin/tiddl download url https://listen.tidal.com/album/";
        // sysstring="/home/hans/.local/bin/tidal-dl -l 'https://listen.tidal.com/album/";
        sysstring = sysstring + playlist_song;
        sysstring = sysstring + "'";  
      } else {
        sysstring="/home/hans/.venvs/tiddl/bin/tiddl download url https://listen.tidal.com/album/";
        sysstring = sysstring + playlist_song;
      }
      error=do_system_call_with_timeout(sysstring,output, 3600); // wait max 1 hour for download to finish
      // error = system(sysstring.c_str());                                                                      // do it (download songs by tidal-dl)
      printf("Do tiddl : %s \n ",sysstring.c_str());
      // error=run_tidal_dl(playlist_song);
    }
    error=0;
    // then downloaded play the stuf
    // first set homedir from global var have the users homedir
    if ((sndsystem) && (error==0)) {
      // convert m4a files to wav if needed
      temptxt = tidal_download_home;
      temptxt = temptxt + stack[tidalknapnr].feed_artist;
      temptxt = temptxt + "/";
      temptxt = temptxt + stack[tidalknapnr].playlistid;
      temptxt = temptxt + "/";
      entry=0;
      // read dir and find *.flac files.
      if ((dir = opendir (temptxt.c_str())) != NULL) {
        while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
          printf ("%s\n", ent->d_name);
          ffilename=ent->d_name;
          if (ffilename.find(".flac")!= std::string::npos) {
            dir_file_array.push_back(ent->d_name);
            entry++;
          }
        }
        if (dir) closedir (dir);
        // It must be dirs
        // open dir and read it.        
        if ( entry == 0 ) {
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD1/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD1/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD2/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD2/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD3/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD3/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD4/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD4/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD5/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD5/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD6/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD6/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD7/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD7/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD8/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD8/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD9/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD9/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
        }
      } else {
        // could not open directory
        perror ("could not open directory");
        printf("Dir :%s \n ",temptxt.c_str());
        return EXIT_FAILURE;
      }
      // sort playlist files
      if (dir_file_array.size()>0) {
        std::sort(dir_file_array.begin(), dir_file_array.end());

        temptxt1 = tidal_download_home;
        temptxt1 = temptxt1 + stack[tidalknapnr].feed_artist;
        temptxt1 = temptxt1 + "/";
        temptxt1 = temptxt1 + stack[tidalknapnr].playlistid;
        temptxt1 = temptxt1 + "/";
        temptxt1 = temptxt1 + dir_file_array[0];                    // add song nr 1
        // create wav file if not exist by ffmpeg
        if ( file_exists(temptxt1.c_str()) == true ) {
          // convcommand = fmt::format("ffmpeg -y -i '{}' '{}.flac'",temptxt1,temptxt1);
          // error=system(convcommand.c_str());
        }
        // build file path to play.
        playfile = fmt::format("{}{}/{}/{}",tidal_download_home ,stack[tidalknapnr].feed_artist,stack[tidalknapnr].playlistid ,dir_file_array[0]);
        if ( file_exists(playfile.c_str()) == true ) {
          result = sndsystem->setStreamBufferSize(fmodbuffersize, FMOD_TIMEUNIT_RAWBYTES);  
          // start play first song
          result = sndsystem->createSound(playfile.c_str(), FMOD_DEFAULT | FMOD_2D | FMOD_CREATESTREAM  , 0, &sound);
          if ( result == FMOD_OK ) {
            if (sound) result = sndsystem->playSound(sound,NULL, false, &channel);
            if (sndsystem) channel->setVolume(configsoundvolume);                                        // set play volume from configfile          
          }
          sqlstring = fmt::format("update tidalcontentplaylist set play_count=play_count+1 where playlistid={}",stack[tidalknapnr].playlistid);
          mysql_query(conn,sqlstring.c_str());

          // update the db for the rest of the flac files we have downloed to be able to play it in fmod
          // no thread version

          std::string dirpath=stack[tidalknapnr].feed_artist;
          dirpath = dirpath + "/";
          dirpath = dirpath + stack[tidalknapnr].playlistid;
          convert_m4a_to_flac((char *) dirpath.c_str(),tidalknapnr);

          // update play count in db
          sqlstring = fmt::format("update mythtvcontroller.tidalcontent set play_count=play_count+1 where playlistid={}",stack[tidalknapnr].playlistid);
          mysql_query(conn,sqlstring.c_str());

          // hent song names from db
          std::string sql1;
          sql1 = fmt::format("select name, playpath from mythtvcontroller.tidalcontent where playlistid like '{}' order by name",stack[tidalknapnr].playlistid);
          if (mysql_query(conn,sql1.c_str()) != 0) {
            write_logfile(logfile,(char *) "mysql select table error.");
            fprintf(stdout,"ERROR SQL : %s\n",sql);
          }
          // get antal record and update song name + play url
          recnr=0;
          tidal_aktiv_song_antal = 0;
          mysql_res = mysql_store_result(conn);
          if (mysql_res) {
            while ((( mysql_row = mysql_fetch_row(mysql_res)) != NULL )) {
              new_playlist_element.song_name=std::string(mysql_row[0]);
              new_playlist_element.playurl=std::string(mysql_row[1]);
              new_playlist_element.cover_image_url=stack[tidalknapnr].feed_gfx_url;
              tidal_aktiv_song.push_back(new_playlist_element);
              recnr++;
            }
            if (recnr>0) tidal_aktiv_song_antal = recnr-1;                                                   // set antal songs in playlist
          }
          // hent playlistname + artist name + release date from db
          sql1 = fmt::format("select playlistname,tidalcontentartist.artistname,release_date from tidalcontentplaylist left join tidalcontentartist on tidalcontentplaylist.artistid=tidalcontentartist.artistid where playlistid like '{}'",stack[tidalknapnr].playlistid);
          if (mysql_query(conn,sql1.c_str())!=0) {
            write_logfile(logfile,(char *) "mysql select table error.");
            fprintf(stdout,"ERROR SQL : %s\n",sql);
          }
          mysql_res = mysql_store_result(conn);
          if (mysql_res) {
            while ((( mysql_row = mysql_fetch_row(mysql_res)) != NULL )) {
              if (tidal_aktiv_song.size()>0) {
                if (strlen(mysql_row[0])>0) tidal_aktiv_song[0].album_name=std::string(mysql_row[0]);
                tidal_aktiv_song[0].release_date=std::string(mysql_row[2]);
                new_playlist_element.release_date=std::string(mysql_row[2]);
                strcpy( tidal_playlistname,mysql_row[0] );                                            // set playlist name to show
              }
            }
            // set the rest of the songs artist/album info
            recnr=1;
            while(recnr<tidal_aktiv_song_antal) {
              if (recnr<=tidal_aktiv_song.size()) {
                tidal_aktiv_song[recnr].album_name=new_playlist_element.album_name;
                tidal_aktiv_song[recnr].artist_name=new_playlist_element.artist_name;
                tidal_aktiv_song[recnr].release_date=new_playlist_element.release_date;
              }
              recnr++;
            }
            /*
            // set icon texture
            if ( stack[tidalknapnr].textureId ) {
              tidal_aktiv_song[0].cover_image = stack[tidalknapnr].textureId;
              if (tidal_aktiv_song.size()>0) tidal_aktiv_song[0].cover_image = stack[tidalknapnr].textureId;
              aktiv_song_tidal_icon = stack[tidalknapnr].textureId;
            }
            */
            tidal_aktiv_song_nr=0;
          }
        } else {
          printf("Error play file %s does not exist. \n",playfile.c_str());
        }
      }
    } else {
      printf("Error convert files download do not exist. \n");
      exit(0);
    }
  }
  
  if (conn) mysql_close(conn);
  if ((tidal_aktiv_song_antal) && (error==0)) return(tidal_aktiv_song_antal); else return(0);
}




// ************************************************************************************************
//
// start play first song in playlist and download the rest and update the db. (in use)
//
// ************************************************************************************************

int tidal_class::tidal_play_now_search_album(char *playlist_song,int tidalknapnr,bool now) {
  DIR *dir;
  struct dirent *ent;
  std::string output;
  std::string temptxt;
  std::string temptxt1;
  std::string convcommand;
  std::string songpathtoplay;
  std::string destfilename_to_check;
  std::string playfile;
  std::vector <std::string> dir_file_array;
  std::string filename;
  std::string sqlstring;
  std::string ffilename;
  std::string sql_artist;
  static std::string artistname;
  tidal_active_play_info_type new_playlist_element;
  int error=0;
  std::string sysstring;
  int result;
  int entry = 0;
  char sql[4096];
  int recnr;
  char *database = (char *) "mythtvcontroller";  
  std::size_t found;
  int entryindir=0;
  MYSQL *conn;
  MYSQL_RES *mysql_res;
  MYSQL_ROW mysql_row;
  bool skip_download_of_files = false;
  bool swap=true;
  // download stuf to be played if not downloaded before
  // check if exist
  clear_tidal_aktiv_songlist();
  tidal_playingnr=tidalknapnr;
  tidal_aktiv_song_antal=0;                           // playlist antal
  tidal_aktiv_song.clear();

  conn=mysql_init(NULL);
  mysql_real_connect(conn, configmysqlhost,configmysqluser, configmysqlpass, database, 0, NULL, 0);
  // check playlist exist in db
  sqlstring = "select name,playpath,playlistid from tidalcontent where playlistid like ";
  sqlstring = sqlstring + stack_search[tidalknapnr].playlistid;
  if (mysql_query(conn,sqlstring.c_str())!=0) {
    write_logfile(logfile,(char *) "mysql select table error.");
    fprintf(stdout,"ERROR SQL : %s\n",sql);
  }
  mysql_res = mysql_store_result(conn);
  if (mysql_res) {
    while ((((mysql_row = mysql_fetch_row(mysql_res)) != NULL)) && (skip_download_of_files==false)) {
      skip_download_of_files=true;
    }
    tidal_aktiv_song_nr=0;
    tidal_aktiv_song_antal=tidal_aktiv_song.size();
  }
  // if exist in db load the files to play and be happy
  if (skip_download_of_files) {
    sqlstring = "select playlistname,paththumb,playlistid,release_date,artistid from tidalcontentplaylist where playlistid like ";
    sqlstring = sqlstring + stack_search[tidalknapnr].playlistid;
    if (mysql_query(conn,sqlstring.c_str())!=0) {
      write_logfile(logfile,(char *) "mysql select table error.");
      fprintf(stdout,"ERROR SQL : %s\n",sql);
    }
    // set artist name + cover image path on disk
    mysql_res = mysql_store_result(conn);
    if (mysql_res) {
      while (((mysql_row = mysql_fetch_row(mysql_res)) != NULL)) {
        new_playlist_element.artist_name=std::string(mysql_row[4]);
        new_playlist_element.cover_image_url=std::string(mysql_row[1]);
        artistname=std::string(mysql_row[4]);
      }
    }
    recnr=0;
    // get playlist from db
    sqlstring = "select name,playpath,tidalcontent.playlistid,tidalcontentplaylist.paththumb,release_date from mythtvcontroller.tidalcontent , mythtvcontroller.tidalcontentplaylist where tidalcontentplaylist.playlistid=tidalcontent.playlistid and tidalcontentplaylist.playlistid like ";
    sqlstring = sqlstring + stack_search[tidalknapnr].playlistid;
    sqlstring = sqlstring + " order by name";
    if (mysql_query(conn,sqlstring.c_str())!=0) {
      write_logfile(logfile,(char *) "mysql select table error.");
      fprintf(stdout,"ERROR SQL : %s\n",sql);
    }
    // get playlist from db
    // tidal_aktiv_song_antal=0;
    mysql_res = mysql_store_result(conn);
    if (mysql_res) {      
      while (((mysql_row = mysql_fetch_row(mysql_res)) != NULL)) {
        if (recnr>=0) {
          new_playlist_element.artist_name=artistname;
          new_playlist_element.cover_image_url=std::string(mysql_row[3]);
          new_playlist_element.song_name=std::string(mysql_row[0]);
          new_playlist_element.playlistid=std::string(mysql_row[2]);
          new_playlist_element.playurl=std::string(mysql_row[1]);
          new_playlist_element.release_date=std::string(mysql_row[4]);
          tidal_aktiv_song.push_back(new_playlist_element);
        }
        recnr++;
        tidal_aktiv_song_antal++;        
      }
      strcpy(overview_show_band_name , keybuffer);
      if (tidal_aktiv_song_antal>0) tidal_aktiv_song_antal--;
      aktiv_song_tidal_icon = stack_search[tidalknapnr].textureId;
      tidal_aktiv_song_nr=0;
      if (sound) sound->release();                                                                                      // stop last played
      if (tidal_aktiv_song.size()>0) {
        if ( file_exists(tidal_aktiv_song[0].playurl.c_str()) == true ) {
          result = sndsystem->setStreamBufferSize(fmodbuffersize, FMOD_TIMEUNIT_RAWBYTES);  
          // start play first song
          result = sndsystem->createSound(tidal_aktiv_song[0].playurl.c_str(), FMOD_DEFAULT | FMOD_2D | FMOD_CREATESTREAM  , 0, &sound);
          if (result==FMOD_OK) {
            if (sound) result = sndsystem->playSound(sound,NULL, false, &channel);
            if (sndsystem) channel->setVolume(configsoundvolume);                                                         // set play volume from configfile
            //update play count in db
            sqlstring = fmt::format("update mythtvcontroller.tidalcontent set play_count=play_count+1 where playlistid={} and playpath='{}'",stack_search[tidalknapnr].playlistid,tidal_aktiv_song[0].playurl.c_str());
            mysql_query(conn,sqlstring.c_str());
            mysql_res = mysql_store_result(conn);
          }
        }
      }
    }
  }
  // No not happy
  // we have to download all the songs
  //
  if (skip_download_of_files == false) {
    error = 0;
    temptxt = tidal_download_home;
    // temptxt = temptxt + stack[tidalknapnr]->feed_showtxt;
    temptxt = temptxt + stack_search[tidalknapnr].feed_artist;
    temptxt = temptxt + "/";
    temptxt = temptxt + stack_search[tidalknapnr].playlistid;
    temptxt = temptxt + "/";
    printf("Trying to open directory: %s\n", temptxt.c_str());
    if ((dir = opendir (temptxt.c_str())) != NULL) {
      while ((ent = readdir(dir)) != nullptr && !found) {
        std::string filename = ent->d_name;
        // Lav filnavnet om til små bogstaver
        std::transform(
            filename.begin(),
            filename.end(),
            filename.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::tolower(c));
            }
        );
        // Kontroller at filen slutter med .flac
        if (filename.size() >= 5 && filename.compare(filename.size() - 5, 5, ".flac") == 0) {
            printf("FLAC file found: %s. Skip downloading.\n",ent->d_name);
            found = true;
            skip_download_of_files = true;
        }
      }
    }
    if ((!(skip_download_of_files))  && (tidal_aktiv_song_antal==0)) {
      if (file_exists("/bin/gnome-terminal")) {
        sysstring="/bin/gnome-terminal --wait -t 'tidal' -- bash -c '/home/hans/.venvs/tiddl/bin/tiddl download url https://listen.tidal.com/album/";
        // sysstring="/home/hans/.local/bin/tidal-dl-ng dl https://listen.tidal.com/album/";
        sysstring = sysstring + playlist_song;
        sysstring = sysstring + "'";  
      } else {
        sysstring="/home/hans/.venvs/tiddl/bin/tiddl download url 'https://listen.tidal.com/album/";
        sysstring = sysstring + playlist_song;
        sysstring = sysstring + "'";  
      }
      bool status = system(sysstring.c_str());                                                                      // do it (download songs by tidal-dl)
      // bool status=do_system_call_with_timeout(sysstring,output, 3600); // wait max 1 hour for download to finish
      if (status==true) {
        printf("Do tidal-dl-ng : %s \n ",sysstring.c_str());
      } else {
        printf("Error doing tidal-dl-ng : %s \n ",output.c_str());
      }
    }
    error=0;
    // then downloaded play the stuf
    // first set homedir from global var have the users homedir
    if ((sndsystem) && (error==0)) {
      // convert m4a files to wav if needed
      temptxt = tidal_download_home;
      temptxt = temptxt + stack_search[tidalknapnr].feed_artist;
      temptxt = temptxt + "/";
      temptxt = temptxt + stack_search[tidalknapnr].playlistid;
      temptxt = temptxt + "/";
      entry=0;
      // read dir and find *.m4a or *.flac files.
      if ((dir = opendir (temptxt.c_str())) != NULL) {
        while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
          printf ("%s\n", ent->d_name);
          ffilename=ent->d_name;
          if (ffilename.find(".flac")!= std::string::npos) {
            // dir_file_array[entry]=ent->d_name;
            dir_file_array.push_back(ent->d_name);
            entry++;
          }
        }
        if (dir) closedir (dir);
        // It must be dirs
        // open dir and read it.
        if ( entry == 0 ) {
          temptxt = tidal_download_home;
          temptxt = temptxt + stack_search[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD1/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD1/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }

          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD2/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD2/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD3/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD3/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD4/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD4/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD5/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD5/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD6/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD6/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD7/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD7/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD8/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD8/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
          temptxt = tidal_download_home;
          temptxt = temptxt + stack[tidalknapnr].feed_showtxt;
          temptxt = temptxt + "/CD9/";
          if ((dir = opendir (temptxt.c_str())) != NULL) {
            while (((ent = readdir (dir)) != NULL) && (entry<1000)) {
              ffilename=ent->d_name;
              if (ffilename.find(".flac") != std::string::npos) {
                std::string sndfile;
                sndfile="CD9/";
                sndfile= sndfile + ent->d_name;
                dir_file_array.push_back(sndfile);
                entry++;
              }
            }
            if (dir) closedir (dir);
          }
        }
      } else {
        // could not open directory
        perror ("could not open directory");
        printf("Dir :%s \n ",temptxt.c_str());
        return EXIT_FAILURE;
      }
      // sort playlist files
      std::sort(dir_file_array.begin(), dir_file_array.end());
      temptxt1 = tidal_download_home;
      if (dir_file_array.empty()==false) {
        temptxt1 = temptxt1 + stack_search[tidalknapnr].feed_artist;
        temptxt1 = temptxt1 + "/";
        temptxt1 = temptxt1 + stack_search[tidalknapnr].playlistid;
        temptxt1 = temptxt1 + "/";
        temptxt1 = temptxt1 + dir_file_array[0];                    // add song
        temptxt1 = temptxt1 + ".flac";                              // add song
        // create wav file if not exist by ffmpeg
        if ( file_exists(temptxt1.c_str()) == true ) {
          // convcommand = fmt::format("/usr/bin/ffmpeg -y -i '{}' '{}.flac'",temptxt1,temptxt1);
          // error=system(convcommand.c_str());
        }
        // build file path to play.
        playfile = fmt::format("{}{}/{}/{}",tidal_download_home ,stack_search[tidalknapnr].feed_artist ,stack_search[tidalknapnr].playlistid ,dir_file_array[0]);
        if ( file_exists(playfile.c_str()) == true ) {
          result = sndsystem->setStreamBufferSize(fmodbuffersize, FMOD_TIMEUNIT_RAWBYTES);  
          // start play first song
          result = sndsystem->createSound(playfile.c_str(), FMOD_DEFAULT | FMOD_2D | FMOD_CREATESTREAM  , 0, &sound);
          if ( result == FMOD_OK ) {
            if (sound) result = sndsystem->playSound(sound,NULL, false, &channel);
            if (sndsystem) channel->setVolume(configsoundvolume);                                        // set play volume from configfile          
          }
          sqlstring = fmt::format("update tidalcontentplaylist set play_count=play_count+1 where playlistid={}",stack_search[tidalknapnr].playlistid);
          mysql_query(conn,sqlstring.c_str());

          // update the db for the rest of the flac files we have downloed to be able to play it in fmod
          // no thread version
          
          std::string dirpath=stack_search[tidalknapnr].feed_artist;
          dirpath = dirpath + "/";
          dirpath = dirpath + stack_search[tidalknapnr].playlistid;
          convert_m4a_to_flac((char *) dirpath.c_str(), tidalknapnr);

          // update play count in db
          sqlstring = fmt::format("update mythtvcontroller.tidalcontent set play_count=play_count+1 where playlistid={}",stack_search[tidalknapnr].playlistid);
          mysql_query(conn,sqlstring.c_str());

          // hent song names from db
          std::string sql1;
          sql1 = fmt::format("select name, playpath from mythtvcontroller.tidalcontent where playlistid like '{}' order by name",stack_search[tidalknapnr].playlistid);
          if (mysql_query(conn,sql1.c_str()) != 0) {
            write_logfile(logfile,(char *) "mysql select table error.");
            fprintf(stdout,"ERROR SQL : %s\n",sql);
          }
          // get antal record and update song name + play url
          recnr=0;
          tidal_aktiv_song_antal = 0;
          mysql_res = mysql_store_result(conn);
          if (mysql_res) {
            while ((( mysql_row = mysql_fetch_row(mysql_res)) != NULL )) {
              // strcpy( tidal_aktiv_song[recnr].song_name, mysql_row[0] );
              // strcpy( tidal_aktiv_song[recnr].playurl, mysql_row[1] );
              new_playlist_element.song_name=std::string(mysql_row[0]);
              new_playlist_element.playurl=std::string(mysql_row[1]);
              new_playlist_element.cover_image_url=stack_search[tidalknapnr].feed_gfx_url;
              tidal_aktiv_song.push_back(new_playlist_element);
              // printf("recnr %d add tidal playlist song to list %s \n",recnr,mysql_row[0]);
              recnr++;
            }
            if (recnr>0) tidal_aktiv_song_antal = recnr-1;                                                   // set antal songs in playlist
          }
          // hent playlistname + artist name + release date from db
          sql1 = fmt::format("select playlistname,tidalcontentartist.artistname,release_date from tidalcontentplaylist left join tidalcontentartist on tidalcontentplaylist.artistid=tidalcontentartist.artistid where playlistid like '{}'",stack_search[tidalknapnr].playlistid);
          if (mysql_query(conn,sql1.c_str())!=0) {
            write_logfile(logfile,(char *) "mysql select table error.");
            fprintf(stdout,"ERROR SQL : %s\n",sql);
          }
          mysql_res = mysql_store_result(conn);
          if (mysql_res) {
            while ((( mysql_row = mysql_fetch_row(mysql_res)) != NULL )) {
              if (strlen(mysql_row[0])>0) tidal_aktiv_song[0].album_name=std::string(mysql_row[0]);
              // if (strlen(mysql_row[1])>0) strcpy( tidal_aktiv_song[0].artist_name,mysql_row[1] ); // crash
              tidal_aktiv_song[0].release_date=std::string(mysql_row[2]);

              new_playlist_element.release_date=std::string(mysql_row[2]);
              strcpy( tidal_playlistname,mysql_row[0] );                                            // set playlist name to show
            }
            // set the rest of the songs artist/album info
            recnr=1;
            while(recnr<tidal_aktiv_song_antal) {
              if (recnr<=tidal_aktiv_song.size()) {
                tidal_aktiv_song[recnr].album_name=new_playlist_element.album_name;
                tidal_aktiv_song[recnr].artist_name=new_playlist_element.artist_name;
                tidal_aktiv_song[recnr].release_date=new_playlist_element.release_date;
              }
              recnr++;
            }
            // set icon texture
            if ( stack_search[tidalknapnr].textureId ) {
              tidal_aktiv_song[0].cover_image = stack_search[tidalknapnr].textureId;
              if (tidal_aktiv_song.size()>0) tidal_aktiv_song[0].cover_image = stack_search[tidalknapnr].textureId;
              aktiv_song_tidal_icon = stack_search[tidalknapnr].textureId;
            }
            tidal_aktiv_song_nr=0;
          }
        } else {
          printf("Error play file %s does not exist. \n",playfile.c_str());
        }
      } else {
        printf("Error empty playlist \n");
        if (conn) mysql_close(conn);
        return(0);
      }
    } else {
      printf("Error convert files download do not exist. \n");
      if (conn) mysql_close(conn);
      exit(0);
    }
  }
  if (conn) mysql_close(conn);
  if ((tidal_aktiv_song_antal) && (error==0)) return(tidal_aktiv_song_antal); else return(0);
}


// ****************************************************************************************
//
// play song (in use).
//
// ****************************************************************************************

int tidal_class::tidal_play_now_song(char *playlist_song,int tidalknapnr,bool now) { 
  std::string songpath;
  int result;  
  if (sndsystem) {
    result = sndsystem->setStreamBufferSize(fmodbuffersize, FMOD_TIMEUNIT_RAWBYTES);  
    result = sndsystem->createSound(playlist_song, FMOD_DEFAULT | FMOD_2D | FMOD_CREATESTREAM  , 0, &sound);
    if (result==FMOD_OK) {
      if (sound) {
        result = sndsystem->playSound(sound,NULL, false, &channel);                       // start play
        set_tidal_playing_flag(true);        
      }
      if (sndsystem) channel->setVolume(configsoundvolume);                                        // set play volume from configfile
    }
    /*
    if (stack[tidalknapnr].feed_showtxt.length()>0) 
      tidal_aktiv_song[0].song_name=stack[tidalknapnr].feed_showtxt.c_str();
      */
  }
  if (result!=FMOD_OK) return(1); else return(0);
}


// ****************************************************************************************
//
//
//
// ****************************************************************************************


int tidal_class::tidal_do_we_play() {
  if (sound) return(1); else return(0);
}

// ****************************************************************************************
//
// Stop play
//
// ****************************************************************************************


int tidal_class::tidal_pause_play() {
  // tidal_playingnr=-1;
  sound->release();                                                                       // stop last playing song 
  set_tidal_playing_flag(false);
  return(1);
}

// ****************************************************************************************
//
// load icons texture
//
// ****************************************************************************************

int tidal_class::load_tidal_iconoversigt() {
  int nr=0;
  int loadstatus;
  char *imagenamepointer;
  char tmpfilename[2000];
  char downloadfilename[2900];
  char downloadfilenamelong[5000];
  this->gfx_loaded=false;                                                           // set loaded flag to false
  while(nr<=streamantal()) {
    if ((stack.size()>0) && (stack[nr].feed_gfx_url.length()>0)) {
      if (stack[nr].textureId==0) {
        // if url
        if (strncmp("http",stack[nr].feed_gfx_url.c_str(),4)==0) {
          imagenamepointer = strrchr((char *) stack[nr].feed_gfx_url.c_str(),'\/');
          if ( imagenamepointer ) {
            if (strlen(imagenamepointer)<1990) {
              strcpy(tmpfilename,localuserhomedir);
              strcat(tmpfilename,"tidal_stuf/tidal_gfx/");
              strcat(tmpfilename,imagenamepointer+1);
              strcat(tmpfilename,".jpg");
              stack[nr].textureId=loadTexture (tmpfilename);
            }
          }
        } else {
          // else load normal from disk
          if ((!(stack[nr].textureId)) && (stack[nr].feed_gfx_url.length()>0)) {
            if (stack[nr].feed_gfx_url.length()>0) stack[nr].textureId=loadTexture ((char *) stack[nr].feed_gfx_url.c_str());          // load texture
          }
        }
      }
    }
    nr++;
  }
  // set loaded flag in class
  if (nr>0) this->gfx_loaded = true; else this->gfx_loaded = false;
  gfx_loaded = true;
  return(1);
}




// ****************************************************************************************
//
// WORKS OK
// gettoken from Tidal
//
// ****************************************************************************************


int tidal_class::gettoken() {
  std::size_t foundpos;
  char auth_kode[1024];
  std::string response_string;
  std::string response_val;
  int httpCode;
  CURLcode res;
  json_char *json;
  json_value *value;
  struct curl_slist *chunk = NULL;
  strcpy(auth_kode,"Authorization: Bearer ");
  strcat(auth_kode,tidaltoken);
  CURL *curl = curl_easy_init();
  printf("Get token now\n\n");
  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL, "https://cdn.jsdelivr.net/gh/yaronzz/CDN@latest/app/tidal/tokens.json");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_curl_writeFunction);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt (curl, CURLOPT_VERBOSE, 0L);
    /* Add a custom header */
    chunk = curl_slist_append(chunk, "Accept: application/json");
    chunk = curl_slist_append(chunk, "Content-Type: application/json");
    chunk = curl_slist_append(chunk, auth_kode);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, chunk);
    res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
    }
    // always cleanup
    curl_easy_cleanup(curl);
    if (httpCode == 200) {
      printf("%s \n", response_string.c_str());
      //printf("resp length %d \n",response_string.length());
      value = json_parse((char *) response_string.c_str(),response_string.length());          // parser
      if (value) {
        process_value_token(value, 0,0);                                                        // fill tokenid1+2
        json_value_free(value);                                                                 // json clean up
      }
    }
  }
  return(httpCode);
}



// ****************************************************************************************
//
// New get users play and favorite playlists
// do not work for now
//
// ****************************************************************************************

int tidal_class::get_users_playlist_plus_favorite(bool cleandb) {  
  std::size_t foundpos;
  char auth_kode[1024];
  std::string response_string;
  std::string response_val;
  std::string url;
  int httpCode;
  CURLcode res;
  json_char *json;
  json_value *value;
  struct curl_slist *chunk = NULL;
  strcpy(auth_kode,"Authorization: Bearer ");
  strcat(auth_kode,tidaltoken);
  CURL *curl = curl_easy_init();
  // userid="12";
  url = TIDAL_ME_PLAYLISTS_ITEMS_URL;
  /*
  url = "https://api.tidal.com/v1/users/";
  url = url + userid;
  url = url + "/playlistsAndFavoritePlaylists?countryCode=US";
  */
  printf("Get users playlist and favorite playlist's \n\n");
  write_logfile(logfile,(char *) "tidal Get users playlist and favorite playlist");
  if (curl) {    
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_curl_writeFunction);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt(curl, CURLOPT_COOKIE, "cookies.txt");
    curl_easy_setopt(curl, CURLOPT_COOKIEFILE, "cookies.txt");
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);
    /* Add a custom header */
    chunk = curl_slist_append(chunk, "Accept: application/json");
    chunk = curl_slist_append(chunk, "Content-Type: application/json");
    chunk = curl_slist_append(chunk, auth_kode);                                  // header
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, chunk);
    res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
    }
    // always cleanup
    curl_easy_cleanup(curl);
    if (httpCode == 200) {
      printf("***** %s ***** \n", response_string.c_str());
      //printf("resp length %d \n",response_string.length());
      value = json_parse((char *) response_string.c_str(),response_string.length());          // parser
      process_value_token(value, 0,0);                                                        // fill tokenid1+2
      json_value_free(value);                                                                 // json clean up
    } else {
      printf("***** ERROR ***** \n");
      printf("***** %s ***** \n", response_string.c_str());
      write_logfile(logfile,(char *) "Tidal error get users playlists and favorite");
    }
  }
  return(httpCode);
}




// ****************************************************************************************
//
// NOT in use.
//
// ****************************************************************************************


int tidal_class::tidal_refresh_token() {
  std::size_t foundpos;
  char auth_kode[1024];
  std::string response_string;
  std::string response_val;
  int httpCode=0;
  CURLcode res;
  struct curl_slist *chunk = NULL;
  char doget[2048];
  char data[4096];
  char call[4096];
  CURL *curl;
  FILE *tokenfil;
  char *base64_code;
  char newtoken[1024];
  char post_playlist_data[1024];
  char errbuf[CURL_ERROR_SIZE];
  strcpy(newtoken,"");
  curl = curl_easy_init();
  if ((curl) && (strcmp(tidaltoken_refresh,"")!=0)) {
    // add userinfo + basic auth
    curl_easy_setopt(curl, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
    curl_easy_setopt(curl, CURLOPT_USERNAME, tidal_client_id.c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, tidal_secret_id.c_str());
    /* Add a custom header */
    //chunk = curl_slist_append(chunk, "Accept: application/json");
    //chunk = curl_slist_append(chunk, "Content-Type: application/json");
    //
    curl_easy_setopt(curl, CURLOPT_URL, TIDAL_TOKEN_URL);
    // ask libcurl to use TLS version 1.3 or later
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_3);    
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tidal_curl_writeFunction);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (char *) &response_string);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);
    curl_easy_setopt(curl, CURLOPT_POST, 1);
    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, errbuf);
    /* Add a custom header */
    //chunk = curl_slist_append(chunk, "Accept: application/json");
    //chunk = curl_slist_append(chunk, "Content-Type: application/json");
    //chunk = curl_slist_append(chunk, base64_code);
    errbuf[0] = 0;
    // set type post
    //curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "POST");
    //sprintf(post_playlist_data,"{\"grant_type\":\"refresh_token\",\"refresh_token\":%s}",spotifytoken_refresh);
    sprintf(post_playlist_data,"grant_type=refresh_token&refresh_token=%s&client_id=%s",tidaltoken_refresh,"");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_playlist_data);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, strlen(post_playlist_data));
    res = curl_easy_perform(curl);
    if(res != CURLE_OK) {
      size_t len = strlen(errbuf);
      fprintf(stderr, "\nlibcurl: (%d) ", res);
      if(len)
        fprintf(stderr, "%s%s", errbuf,((errbuf[len - 1] != '\n') ? "\n" : ""));
      else
        fprintf(stderr, "%s\n", curl_easy_strerror(res));
    }
    // get respons code
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    if (res != CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n",curl_easy_strerror(res));
    }
    if (httpCode == 200) {
      write_logfile(logfile,(char *) "Tidal new token.");
      printf("%s \n", response_string.c_str());
      //printf("resp length %d \n",response_string.length());
      //value = json_parse((char *) response_string.c_str(),response_string.length());          // parser
      //process_value_playinfo(value, 0,0);                                                     // fill play info
      if ((response_string.size()>12) && (response_string.compare(2,12,"access_token")==0)) {
        strncpy(newtoken,response_string.c_str()+17,180);
        newtoken[181]='\0';
        write_logfile(logfile,(char *) "Spotify token valid.");
        strcpy(tidaltoken,newtoken);                                         // update spotify token
      }
    } else {
      fprintf(stderr,"Error code httpCode %d \n. ",httpCode);
      fprintf(stderr,"Curl error: %s\n", curl_easy_strerror(res));
    }
    // always cleanup
    curl_easy_cleanup(curl);
  }
  return(httpCode);
}



// ****************************************************************************************
//
// clear tidal aktiv songlist
//  
// ****************************************************************************************

void tidal_class::clear_tidal_aktiv_songlist() {
  int recnr=0;
  tidal_aktiv_song_antal=0;                                                      // reset antal songs in playlist
  tidal_aktiv_song_nr=0;                                                         // reset active song nr  
  tidal_aktiv_song.clear();
}


// ****************************************************************************************
//
// Draw cover with icon overlay
//
// ****************************************************************************************


void tidal_class::drawcover(int x, int y, int w, int h, GLuint textureId, GLuint textureId2,int id, int stream_key_selected,Color4 color) {
  renderer.AddTextureRect(id,textureId2, x, y, w, h,color.r,color.g,color.b,color.a);
  renderer.AddTextureRect(id,textureId, x+5, y+5, w-10, h-10,color.r,color.g,color.b,color.a);
  if ((id-100)==tidal_oversigt.tidal_playingnr) {
    renderer.AddTextureRect(id,playing_tidal_icon_texture, x+w-40, y+h-40, 40, 40,1,1,1,1);
  }
}



// ****************************************************************************************
//
// Draw tidal item (in use)
//
// ****************************************************************************************


void tidal_class::draw_tidal_item(float x,float y,int ii, GLuint normal_icon, GLuint empty_icon, int stream_key_selected, float introProgress) {
  if (ii < 0 || ii >= static_cast<int>(stack.size()))
    return;
  const float p = std::clamp(introProgress, 0.0f, 1.0f);
  if (p <= 0.0f)
    return;
  auto& item = stack.at(ii);
  // ---- LOAD COVER ------------------------------------------
  if (item.textureId == 0 && !item.feed_gfx_url.empty()) {
    if (file_exists(item.feed_gfx_url.c_str())) {
      item.textureId = loadTexture(const_cast<char*>(item.feed_gfx_url.c_str()));
    } else {
      item.feed_gfx_url.clear();
    }
  }
  GLuint fallback = empty_icon ? empty_icon : onlineradio_empty;
  GLuint texture = item.textureId ? item.textureId : fallback;
  // ---- INTRO -----------------------------------------------
  float remaining = 1.0f - p;
  // Starter 60 pixels under sin normale placering.
  float animatedY = y + 60.0f * remaining * remaining * remaining;
  // Ease-out-back: 85 % -> ca. 103 % -> 100 %.
  const float overshoot = 2.6f;
  float u = p - 1.0f;
  float backEase = 1.0f + (overshoot + 1.0f) * u * u * u + overshoot * u * u;
  float scale = 0.85f + 0.15f * backEase;
  // Fade ind i den første del af animationen.
  float alpha = std::clamp(p / 0.4f, 0.0f, 1.0f);
  alpha = alpha * alpha * (3.0f - 2.0f * alpha);
  // ---- MARKERET COVER --------------------------------------
  bool selected = (ii == stream_key_selected - 1);
  float baseSize = selected ? 164.0f : 160.0f;
  float coverX = x + (selected ? 18.0f : 20.0f);
  float coverY = animatedY + (selected ? 18.0f : 10.0f);
  // Start pulseringen, når hele introen er færdig.
  static auto pulseStart = std::chrono::steady_clock::now();
  static bool pulseActive = false;
  if (!selected || !tidalIntroFinished) {
    if (selected)
      pulseActive = false;
  } else {
    auto now = std::chrono::steady_clock::now();
    if (!pulseActive) {
      pulseStart = now;
      pulseActive = true;
    }
    float seconds = std::chrono::duration<float>(now - pulseStart).count();
    baseSize += std::sin(seconds * 4.8f) * 4.0f;
  }
  // Skalering omkring coverets centrum.
  float size = baseSize * scale;
  coverX += (baseSize - size) * 0.5f;
  coverY += (baseSize - size) * 0.5f;
  if (ii==tidal_icon_over-100) {
    renderer.AddTextureRect(ii + 100,texture,coverX,coverY,size,size,1.0f, 1.0f, 1.0f, 1.0f);
  } else {
    alpha=alpha-0.15f;
    renderer.AddTextureRect(ii + 100,texture,coverX,coverY,size,size,1.0f, 1.0f, 1.0f, alpha);
  }
  // ---- TITEL OG KUNSTNER ------------------------------------
  // Samme bevægelse som coveret, men ingen skalering.
  std::string text = fmt::format("{:^20}", item.feed_showtxt);
  drawLinesOfTextfont(&myfont,text,x + 18.0f,animatedY + 185.0f,18, 22, 2, 2, true);
  if (item.feed_showtxt.length() < 21) {
    text = fmt::format("{:^20}", item.feed_artist);
    drawLinesOfTextfont(&myfont,text, x + 18.0f,animatedY + 203.0f, 18, 22, 1, 1, true);
  }
}




// ****************************************************************************************
//
// Draw tidal item (not in use)
//
// ****************************************************************************************

/*

void tidal_class::draw_tidal_item(int x, int y,int ii,GLuint normal_icon,GLuint empty_icon, int stream_key_selected) {
  // Baggrund
  static float sinh=0.0;
  std::string temprgtxt;
  std::string gfxfilename;
  GLuint texture;
  Color4 highcolor={0.30f, 0.50f, 0.90f, 1.0f};
  Color4 normalcolor={0.15f, 0.15f, 0.15f, 1.0f};
  // Cover
  if (ii<stack.size()) {
    gfxfilename = stack[ii].feed_gfx_url;
    // used
    // float fontsize=float (configdefaulttidalfontsize/120)*2;
    // test
    float fontsize=1.0f;
    if (gfxfilename.size() > 0) {
      // load texture if not loaded
      if (stack.at(ii).textureId == 0) {
        if (file_exists(gfxfilename.c_str())) {
          stack.at(ii).textureId = loadTexture((char *) gfxfilename.c_str());
        } else stack.at(ii).feed_gfx_url="";
      }
    }
    // Titel
    temprgtxt = fmt::format("{:^20}",stack.at(ii).feed_showtxt);
    // temprgtxt.resize(20);
    if (stack.at(ii).textureId ) texture = stack.at(ii).textureId; else texture = onlineradio_empty;
    if (ii == stream_key_selected-1) {
      // drawcover(x + 18, y + 18, 164  + sin(sinh)*4, 164  + sin(sinh)*4, texture , onlineradio_empty,ii+100,stream_key_selected);
      drawLinesOfTextfont(&myfont,temprgtxt, x + 18, y + 185, 18, 22, 2, 2, true);
      // if room show artist name
      if (stack.at(ii).feed_showtxt.length()<21) {
        temprgtxt = fmt::format("{:^20}",stack.at(ii).feed_artist);                           // feed_artist);
        drawLinesOfTextfont(&myfont,temprgtxt, x + 18, y + 185+18, 18, 22, 1, 1, true);
      }
      sinh = sinh + 0.08f;
      if (sinh>(M_PI*2)) sinh=0.0f;
    } else {
      // drawcover(x + 20, y + 10, 160, 160, texture , onlineradio_empty,ii+100,stream_key_selected);
      // renderer.AddText(&myfont,x + 18, y + 200,temprgtxt,1,1,1,1);
      drawLinesOfTextfont(&myfont,temprgtxt, x + 18, y + 185, 18, 22, 2, 2, true);
      if (ii<stack_search.size()) {
        if (stack.at(ii).feed_showtxt.length()<21) {
          temprgtxt = fmt::format("{:^20}",stack.at(ii).feed_artist);                           // feed_artist);
          drawLinesOfTextfont(&myfont,temprgtxt, x + 18, y + 185+18, 18, 22, 1, 1, true);
        }
      }
    }
  }
}

*/


// ****************************************************************************************
//
// Draw search tidal item
//
// ****************************************************************************************

void tidal_class::draw_tidal_search_item(int x, int y,int ii,GLuint normal_icon,GLuint empty_icon, int stream_key_selected) {
  // Baggrund
  static float sinh=0.0;
  std::string temprgtxt;
  std::string gfxfilename;
  GLuint texture;
  Color4 highcolor={1.00f, 1.00f, 0.90f, 0.85f};
  Color4 highcolor_mouseover={1.00f, 1.00f, 0.90f, 1.0f};
  Color4 normalcolor={1.0f, 1.0f, 0.90f, 0.85f};
  gfxfilename = stack_search.at(ii).feed_gfx_url;
  float fontsize=1.0f;
  if ((stack_search.size()>0) && (ii<stack_search.size())) {
    // load texture if not loaded
    if (stack_search.at(ii).textureId == 0) {
      if (file_exists(gfxfilename.c_str())) {
        stack_search.at(ii).textureId = loadTexture((char *) gfxfilename.c_str());
      } else stack_search.at(ii).feed_gfx_url="";
    }
    // Titel
    temprgtxt = fmt::format("{:^20}",stack_search.at(ii).feed_showtxt);
    if (stack_search.at(ii).textureId ) texture = stack_search.at(ii).textureId; else texture = onlineradio_empty;
    if (ii == stream_key_selected-1) {
      if (y>search_startY-30) {
        if (ii==tidal_icon_over-100) {
          drawcover(x + 18, y + 18, 164  + sin(sinh)*4, 164  + sin(sinh)*4, texture , onlineradio_empty,ii+100,stream_key_selected,highcolor_mouseover);
        } else {
          drawcover(x + 18, y + 18, 164  + sin(sinh)*4, 164  + sin(sinh)*4, texture , onlineradio_empty,ii+100,stream_key_selected,normalcolor);
        }
        drawLinesOfTextfont(&myfont,temprgtxt, x + 18, y + 200, 18, 22, 2, 2, true);
        // if room show artist name
        if (stack_search.at(ii).feed_showtxt.length()<21) {
          temprgtxt = fmt::format("{:^20}",stack_search.at(ii).feed_artist);                           // feed_artist);
          // drawLinesOfText(temprgtxt, x + 18, y - 8, fontsize, 22, 2, 2, true);
        }
      }
    } else {
      if (y>search_startY-30) {
        if (ii==tidal_icon_over-100) {
          drawcover(x + 20, y + 10, 160, 160, texture , onlineradio_empty,ii+100,stream_key_selected,highcolor_mouseover);
        } else {
          drawcover(x + 20, y + 10, 160, 160, texture , onlineradio_empty,ii+100,stream_key_selected,normalcolor);
        }
        drawLinesOfTextfont(&myfont,temprgtxt, x + 18, y + 185, 18, 22, 2, 2, true);
        // if room show artist name
        if (ii<stack_search.size()) {
          if (stack_search.at(ii).feed_showtxt.length()<21) {
            temprgtxt = fmt::format("{:^20}",stack_search.at(ii).feed_artist);                           // feed_artist);
            drawLinesOfTextfont(&myfont,temprgtxt, x + 18, y + 185+18, 18, 22, 1, 1, true);
          }
        }
      }
    }
  }
}


//
//
// get text width for tidal search item
//
//

float getTextWidth(const std::string& text, float scale) {
  float width = 0.0f;
  for (char c : text){
    // Character ch = characters[c];
    // width += ch.advance * scale;  // glyph advance
  }
  return width;
}



// ************************************************************************************************************************
//
// Show tidal view
//
// ************************************************************************************************************************

void tidal_class::show_tidal_oversigt1(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected) {
  if (itemsPerRow <= 0 || rowHeight <= 0)
    return;
  // ---- KINETIC SCROLL ---------------------------------------
  scrollVel *= friction;
  scrollPos += scrollVel;
  if (std::fabs(scrollVel) < 0.01f)
    scrollVel = 0.0f;
  int totalRows = static_cast<int>(std::ceil(static_cast<float>(stack.size()) / itemsPerRow));
  float maxScroll = std::max(0.0f,totalRows * static_cast<float>(rowHeight) - static_cast<float>(viewHeight));
  if (scrollPos < 0.0f) {
    scrollPos = 0.0f;
    scrollVel = 0.0f;
  } else if (scrollPos > maxScroll) {
    scrollPos = maxScroll;
    scrollVel = 0.0f;
  }
  if (stack.empty())
    return;
  // ---- PLACERING -------------------------------------------
  int firstRow = static_cast<int>(scrollPos / rowHeight);
  float subOff = std::fmod(scrollPos, static_cast<float>(rowHeight));
  int firstIndex = firstRow * itemsPerRow;
  int visibleRows = static_cast<int>(std::ceil((static_cast<float>(viewHeight) + subOff) / rowHeight));
  int drawCount = std::min((visibleRows + 1) * itemsPerRow,static_cast<int>(stack.size()) - firstIndex);
  // Kun rækkernes faktiske indhold i visningen styrer bølgen.
  int introCount = std::min(visibleRows * itemsPerRow,static_cast<int>(stack.size()) - firstIndex);
  if (drawCount <= 0 || introCount <= 0)
    return;
  int introRows = (introCount + itemsPerRow - 1) / itemsPerRow;
  int introCols = std::min(itemsPerRow, introCount);
  // ---- INTRO START -----------------------------------------
  const auto now = std::chrono::steady_clock::now();
  if (!tidalIntroStarted) {
    tidalIntroStart = now;
    tidalIntroScrollStart = scrollPos;

    tidalIntroStarted = true;
    tidalIntroFinished = false;
  }
  float elapsed = std::chrono::duration<float>(now - tidalIntroStart).count();
  const float duration = 0.65f;
  int maxWaveStep = (introRows - 1) + (introCols - 1);
  // Begræns hele bølgens forsinkelse til 0,35 sekunder.
  float waveDelay = maxWaveStep > 0 ? std::min(0.05f, 0.35f / maxWaveStep) : 0.0f;
  float introEnd = duration + maxWaveStep * waveDelay;
  // Ved scrolling afsluttes introen, så nye rækker vises normalt.
  if (elapsed >= introEnd || std::fabs(scrollPos - tidalIntroScrollStart) > 0.5f) {
    tidalIntroFinished = true;
  }
  // ---- RENDER ----------------------------------------------
  for (int i = 0; i < drawCount; ++i) {
    int index = firstIndex + i;
    int col = i % itemsPerRow;
    int row = i / itemsPerRow;
    float x = startX + col * itemWidth + 20.0f;
    float y = startY + row * rowHeight - subOff - 20.0f;
    float progress = 1.0f;
    if (!tidalIntroFinished) {
      // Ekstra bufferrække venter på introens afslutning.
      if (i >= introCount)
        continue;
      // Nederste højre først, øverste venstre sidst.
      int waveStep = (introRows - 1 - row) + (introCols - 1 - col);
      float delay = waveStep * waveDelay;
      progress = std::clamp((elapsed - delay) / duration, 0.0f, 1.0f);
    }
    draw_tidal_item( x, y, index, normal_icon, empty_icon, stream_key_selected, progress);
  }
}


/*

void tidal_class::show_tidal_oversigt(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected) {
  // ---- KINETIC SCROLL ---------------------------------------
  scrollVel *= friction;
  scrollPos += scrollVel;
  if (fabs(scrollVel) < 0.01f) scrollVel = 0;
  int totalRows   = (int)ceil((float)stack.size() / itemsPerRow);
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
  int ssofset     = firstRow * itemsPerRow;
  int screenTop = startY;
  int xof = startX;
  int visibleItems = (visibleRows + 2) * itemsPerRow;
  // ---- RENDER -----------------------------------------------
  for (int i = 0; i < visibleItems && (ssofset+i) < stack.size();i++) {
    int index = ssofset + i;
    int col = i % itemsPerRow;
    int row = i / itemsPerRow;
    int x = startX + col * itemWidth + 40;
    int y = startY + row * rowHeight - subOff - 20;
    draw_tidal_item(x,y,index, normal_icon, normal_icon, stream_key_selected);
  }
}


*/



// ****************************************************************************************
//
// Draw cursor (used in search view)
//
// ****************************************************************************************

void Drawcursor_tidal(int x,int y,std::string tekst) {
  using Clock = std::chrono::steady_clock;
  const auto now = Clock::now().time_since_epoch();
  const auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(now).count();
  // Cursoren vises 500 ms og skjules 500 ms
  if (((milliseconds / 500) % 2) == 0)
    return;
  int textstringsize;
  textstringsize=renderer.GetTextWidth(&myfont_search_bar,tekst);
  renderer.AddTextureRect(0,0, x+(textstringsize+16), y+18, 6, 38,1,1,1,1);
}

// ************************************************************************************************************************
//
// Show search tidal view
//
// ************************************************************************************************************************


void tidal_class::show_tidal_search_oversigt(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected,std::string searchstring) {
  static time_t rawtime;
  static time_t last_rawtime=0;  
  static bool timefirsttime=false;
  struct timeval lasttime;
  struct timeval tim;
  static bool cursor=true;
  static bool doneloadsearch=false;

  // ---- KINETIC SCROLL ---------------------------------------
  scrollVel *= friction;
  scrollPos += scrollVel;
  if (fabs(scrollVel) < 0.01f) scrollVel = 0;
  int totalRows   = (int)ceil((float) stack_search.size() / itemsPerRow);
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

  rawtime=time(NULL);                                                         // hent now time
  if (timefirsttime==false) {
    timefirsttime=true;
    tim.tv_usec=0;
    lasttime.tv_usec=0;
  }  
  if (last_rawtime==0) {
    last_rawtime=rawtime;
  }
  if (rawtime>(last_rawtime+1)) {
    cursor=!cursor;
    last_rawtime=rawtime;
  }
  // ---- CALC --------------------------------------------------
  int firstRow   = (int)(scrollPos / rowHeight);
  float subOff   = fmod(scrollPos, rowHeight);
  int ssofset     = firstRow * itemsPerRow;
  int screenTop = search_startY;
  int xof = search_startX;
  int visibleItems = (visibleRows + 2) * itemsPerRow;
  switch (searchtype) {
    case 0: renderer.AddTextureRect(0,tidal_big_search_bar_album, 360, 10, 1200, 180,1,1,1,1);
            break;
    case 1: renderer.AddTextureRect(0,tidal_big_search_bar_artist, 360, 10, 1200, 180,1,1,1,1);
            break;
    case 2: renderer.AddTextureRect(0,tidal_big_search_bar_track, 360, 10, 1200, 180,1,1,1,1);
            break;
    default:renderer.AddTextureRect(0,tidal_big_search_bar_artist, 360, 10, 1200, 180,1,1,1,1);
            break;
  }
  // show tidal search string
  if (searchstring!="") {
    renderer.AddText(&myfont_search_bar, 400, 120 ,searchstring,1,1,1,1);
    Drawcursor_tidal(384  ,70,searchstring);
  }
  if (search_loaded==false) doneloadsearch=false;
  if ((search_loaded==true) && (doneloadsearch==false)) {
    doneloadsearch=true;
    // load_tidal_iconoversigt();
  }
  // NEW ---- RENDER -----------------------------------------------
  for (int i = 0; i < visibleItems && (ssofset+i) < stack_search.size();i++) {
    int index = ssofset + i;
    int col = i % itemsPerRow;
    int row = i / itemsPerRow;
    int x = search_startX + col * itemWidth + 20;
    int y = search_startY + row * rowHeight - subOff - 10;
    draw_tidal_search_item(x,y,index, normal_icon, normal_icon, stream_key_selected);
  }
  /*
  if (strlen(overview_show_band_name)>0) {
    std::string txt = "Artist : ";
    txt = txt + overview_show_band_name;
  }
  */
}


// ****************************************************************************************
//
// Show tidal start entry list from file
//
// ****************************************************************************************

void tidal_class::setup_tidal_start_entry() {
  std::string showentry;
  std::string showtxt;
  int startofset=0;
  renderer.AddTextureRect(0,setupscreenback, 300, 100, 1300, 800,1,1,1,1);
  renderer.AddTextureRect(42,_textureupdatetidalview, 310, 110, 180, 81,1,1,1,1);
  renderer.AddText(&myfont2,350 ,300+(6*18) ,"Tidal id.",1,1,1,1);
  renderer.AddText(&myfont,350 ,300+(8*18) ,"Open tidal.com in a web browser and log in.",1,1,1,1);
  renderer.AddText(&myfont,350 ,300+(9*18) ,"The number after /artist/ (here 1566) is the album ID",1,1,1,1);
  renderer.AddText(&myfont,350 ,300+(10*18) ,"That number is used in this tidal editor.",1,1,1,1);
  renderer.AddText(&myfont,350 ,300+(11*18) ,"Look at the address bar (URL). It will look like this:",1,1,1,1);
  renderer.AddText(&myfont,350 ,300+(12*18) ,"https://tidal.com/browse/artist/1566",1,1,1,1);
  if (show_update_process_string.size()>0) {
    showentry = "Artist : ";
    showentry = showentry + show_update_process_artist.c_str();
    renderer.AddText(&myfont,340 ,300+(3*18) ,showentry,1,1,1,1);
    showentry = "processing album : ";
    showentry = showentry + show_update_process_string.c_str();
    renderer.AddText(&myfont,850 ,300+(4*18) ,showentry,1,1,1,1);
  }
  renderer.AddText(&myfont,850 ,302+((0)*18) ,"Tidal id",1,1,1,1);
  for (int n=0;n<28;n++) {    
    if ((startofset+n+1)<tidal_start_playlist_array.size()) {
      showtxt=tidal_start_playlist_array.at(0+startofset+n);
    } else {
      keybuffer1="";
      showtxt=keybuffer1;
    }
    if (n==do_show_setup_select_linie) {
      renderer.AddText(&myfont,850 ,320+((1+n)*18) ,showtxt,1,1,1,1);
    } else {
      renderer.AddText(&myfont,850 ,320+((1+n)*18) ,showtxt,.7,.7,.7,1);
    }
  }
  showtxt=tidal_start_playlist_array.at(do_show_setup_select_linie+startofset);
  float strlength=renderer.GetTextWidth(&myfont, showtxt);
  showcoursornow(848+strlength,318+((do_show_setup_select_linie)*18),0);
}



// ****************************************************************************************
//
// Show tidal setup entry
//
// ****************************************************************************************


void tidal_class::show_setup_tidal() {
  int i;
  int winsizx=100;
  int winsizy=300;
  int xpos=0;
  int ypos=0;
  char text[200];
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  // tidal setup
  // background
  winsizx=700;
  winsizy=800;
  xpos=0;
  ypos=0;
  renderer.AddTextureRect(0,setuptidalback, 400, 300, 600, 500,1,1,1,1);
  // close
  if (setup_icon_over==40) renderer.AddTextureRect(40,_textureclose, 600, 700, 188, 81,1,1,1,1);
  else renderer.AddTextureRect(40,_textureclose, 600, 700, 188, 81,1,1,1,0.5f);
  renderer.AddText(&myfont,450 ,450 ,"Email address ",1,1,1,1);
  renderer.AddText(&myfont,450 ,450+18 ,"Passwords ",1,1,1,1);
  renderer.AddText(&myfont,450 ,450+(4*18) ,"You have to config tiddl for now. If not done.",1,1,1,1);
  renderer.AddText(&myfont,450 ,450+(6*18) ,"Change this settings. in the (homedir).tiddl/config.toml file.",1,1,1,1);
  renderer.AddText(&myfont,450 ,450+(8*18) ,"default  = \"{playlist.uuid}{item.title}\"",1,1,1,1);
  renderer.AddText(&myfont,450 ,450+(9*18) ,"playlist = \"{album.artist}/{album.id}/{item.number:02d}. {item.title}\"",1,1,1,1);
  renderer.AddText(&myfont,450 ,450+(10*18) ,"album    = \"{album.artist}/{album.id}/{item.number:02d}. {item.title}\"",1,1,1,1);
  renderer.AddText(&myfont,450 ,450+(12*18) ,"To get it working. ",1,1,1,1);
  std::string showtxt=tidal_email;
  renderer.AddText(&myfont,450 + 120 ,450 ,showtxt,1,1,1,1);
  showtxt=tidal_password;
  renderer.AddText(&myfont,450 + 120 ,450 + 18,showtxt,1,1,1,1);

  printf("do_show_setup_select_linie = %d keybuffer =%s \n",do_show_setup_select_linie,keybuffer1.c_str());

  float lemail=renderer.GetTextWidth(&myfont, keybuffer1);
  if (do_show_setup_select_linie==0) showcoursornow(570+lemail,432+(do_show_setup_select_linie*18),0);
  if (do_show_setup_select_linie==1) showcoursornow(570,432+((do_show_setup_select_linie)*18),strlen(keybuffer1.c_str()));
  
}
