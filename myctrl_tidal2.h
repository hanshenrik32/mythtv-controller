#ifndef MYCTRL_TIDAL
#define MYCTRL_TIDAL

#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <vector>
#include <atomic>
#include <thread>


#include "json-parser/json.h"

// web server

#include "mongoose-master/mongoose.h"

const int tidal_playlisttype=0;                         // playlist type
const int tidal_songlisttype=1;                         // song list type
const std::string tidal_download_home="/home/hans/Music/tiddl/";

//
// device struct
//

class tidal_device_def {
  public:
    char        id[41];                     // tidal id
    bool        is_active;                  // is it working
    bool        is_private_session;         //
    bool        is_restricted;              // is private
    char        name[200];                  // dev name
    char        devtype[30];                // dev type
    int         devvolume;                  // play volume
    tidal_device_def();
};

struct Color4 {
    float r, g, b, a;
};

//
// playlist/song overview def tidal
//

class tidal_oversigt_type {
  public:
    std::string feed_showtxt;			          // what to show in overview
    std::string feed_name;
    std::string feed_artist;
    std::string feed_desc;
    std::string feed_gfx_url;
    std::string feed_release_date;
    std::string playlistid;
    std::string playlisturl;
    unsigned int feed_group_antal;
    unsigned int numberOfTracks;
    // char        type_of_media[80+1];              // album or single
    std::string type_of_media;              // album or single
    unsigned int feed_path_antal;
    bool        nyt;                              //
    GLuint      textureId;                        // gfx icon loaded
    long        intnr;
    char        type;                             // 0 = playlist, 1 = artist song, 2 = play artist, 3 = play album
    tidal_oversigt_type();                        // constructor
};

//
// to show active song to play in window
//


class tidal_active_play_info_type {                // sample data down here
  public:
    tidal_active_play_info_type();
    long progress_ms;                                   // 27834
    long duration_ms;                                   // 245119
    std::string song_name;                                // Joe Bonamassa
    std::string artist_name;                              // Joe Bonamassa
    std::string cover_image_url;                          // 300*300 pixel (https://i.scdn.co/image/0b8eca8ecc907dc58fbdacbc6ac6b58aca88b805)
    GLuint cover_image;
    std::string album_name;                               // (British Blues Explosion Live)
    std::string release_date;                              //
    long popularity;                                    // (27)
    bool is_playing;                                    // (true)
    std::string playlistid;                               // playlistid
    std::string playurl;
};


// tidal global class

class tidal_class {
  private:
    enum { maxantal=5000 };					                                      // MAX antal rss stream in wiew
    std::vector<tidal_oversigt_type> stack;                               // tidal overview stack
    std::vector<tidal_oversigt_type> stack_search;                        // tidal search overview stack
    tidal_device_def tidal_device[10];
    int tidal_device_antal;                                               // antal device found
    // playlist info
    std::vector<tidal_active_play_info_type> tidal_aktiv_song;           // change to vector (NOT DONE for now)
    int tidal_aktiv_song_antal;					                                  // Antal songs in playlist
    int tidal_aktiv_song_nr;
    bool tidal_update_loaded_begin;    
    //
    // char tidaltoken[512];                                                 // access_token
    char countryCode[512];                                                //
    char tidaltoken_refresh[512];                                         // refresh_token
    int antal;					                       	                            // Antal songs in playlist
    int antal_search;                                 	                    // Antal songs in playlist search
    int antalplaylists_search;
    int antalplaylists;                                                     // antal playlist in view    
    bool tidal_is_pause;                                                  // do we pause

    // used by opdatere_tidal_oversigt_searchtxt_online to process search json result file
    void process_object_tidal_search_result(json_value* value, int depth);
    void process_array_tidal_search_result(json_value* value, int depth);
    // used by opdatere_tidal_oversigt_searchtxt_online to process search json result file
    int process_tidal_search_result(json_value* value, int depth,int x);
    // process_tidal_search_result is used in opdatere_tidal_oversigt_searchtxt_online
    // json parser subs.
    void process_value_token(json_value* value, int depth,int x);
    void process_object_token(json_value* value, int depth);
    void process_array_token(json_value* value, int depth);
    // used by tidal_get_artists_all_albums
    void process_object(json_value* value, int depth);
    void process_value(json_value* value, int depth);
    void process_array(json_value* value, int depth);

    int tidal_get_artists_all_albums(char *artistid,bool force,bool create_db_records,bool search_artist_name);
    int update_song_playcount(const char *playpath);    
    void drawcover(int x, int y, int w, int h, GLuint textureId, GLuint textureId2,int id, int stream_key_selected,Color4 color);
    void convert_m4a_to_flac(char *path,int tidalknapnr);
  public:
    std::atomic<bool> stopSearch{false};                                                      // stop search flag
    std::string loading_search_string;                                                        // used for loading status in search
    bool tidal_is_playing;                                                                    // do we play ?
    int tidal_icon_over=0;                                                                    // used for mouse over
    std::string tiddl_path="";                                                                // ="~/.local/bin/tiddl"; path is found by function run_tidal_dl()
    int setup_select_linie=0;
    // bool tidal_stop_loader_thread=false;
    std::string tidal_email="name@mail.com";
    std::string tidal_password="password";
    int tidal_playingnr=-1;                                                                   // make it private later
    int selected_icon_in_view=1;
    char tidaltoken[512];                                                                     // access_token
    bool do_setup_tidal_start_entry;                                                          // show tidal start id entrys
    bool do_update_tidal_start_entry;                                                         // do the udpate and save / load settings
    std::vector<std::string> tidal_start_playlist_array;                                      // vector for start overview id's
    std::string show_update_process_string;
    std::string show_update_process_artist;
    bool search_loaded;
    bool gfx_loaded;			                                                                    // gfx_loaded = true then gfx is loaded
    bool startplay;
    bool texture_loaded;
    bool reset_amin_in_viewer();
    bool anim_viewer;
    bool anim_viewer_search;
    float anim_angle;
    bool set_search_loaded() { search_loaded=true; return(1); }
    bool get_tidal_update_flag();
    void set_tidal_update_flag(bool flag);
    int loaded_antal;                                                       // antal loaded i loader
    unsigned int tidal_playlist_antal;
    char overview_show_band_name[81];                                       // name of the band show in overview then you search on band and play songs from it
    char overview_show_cd_name[81];                                         // name of the band show in overview then you search on band and play songs from it
    bool search_tidal_online_done;
    bool show_search_result;                                                // are ew showing search result in tidal view ?
    bool search_playlist_song;                                              // search type 1 for song 0 for playlist
    std::string tidal_client_id;
    std::string tidal_secret_id;
    GLuint aktiv_song_tidal_icon;                                           // loaded gfx info for playing
    int active_tidal_device;                                                // active device then get tidal devices or -1
    int active_default_play_device;                                         // active device or -1
    char active_default_play_device_name[256];                              // active device name
    char tidal_playlistname[256];
    char tidal_playlistid[256];
    char client_id[120];                                                    // tidal client id
    std::string client_secret;
    int stream_optionselect;				                                        // bruges til valgt af stream type som skal vises
    void set_texture(int nr,GLuint idtexture);                              // set texture
    bool startup_loaded;					                                          // load stream icons statios list
    bool tidal_oversigt_loaded;                                             //
    int tidal_oversigt_loaded_nr;                                           //
    int tidal_oversigt_nowloading;				                                  // denne tæller op når der loades gfx
    int type;                                                               // 0 = playlist 1 = songs 2 = Artist 3 =
    int searchtype;                                                         // 0 = artist, 1 = album, 2 = playlits, 3 = track
    int get_antal_rss_feeds_sources(MYSQL *conn);                           // get # of rss feeds from db
    // used by webserver
    struct mg_mgr mgr;                                                      // web server
    struct mg_mgr client_mgr;                                               // web server client
    struct mg_connection *c;                                                // connection struct
    // end webserver (NOT IN USE FOR NOW)
    std::string playlist_type;            // playlist type from json file (used to only create playlist then save to db)
    // touch screen scroll
    int downTimeMs=0;
    bool moved=false;
    bool dragging=false;
    bool gettouchbutton;
    int downX=0;
    int downY=0;
    float scrollSpeed=0.8f;
    int lastX=0;
    int lastY=0;
    int lastDX=0;
    int lastDY=0;
    float viewOffsetX=0.0f;
    float viewOffsetY=0.0f;
    // end touch screen scroll
    // new scroll vars
    float scrollPos = 0.0f;
    float scrollVel = 0.0f;
    float friction = 0.90f;
    float velocityX = 0.0f;
    float velocityY = 0.0f;
    float accel    = 2.0f;
    int itemsPerRow = 8;
    int rowHeight   = 198;
    int itemWidth   = 198;
    int startX = 10;
    int startY = 60;
    int viewHeight = 978;  // 780;
    // end new scroll vars
    // search vars
    int search_startX = 10;
    int search_startY = 60+180;
    int search_viewHeight = 660;
    tidal_class();
    ~tidal_class();
    int streamantal() { return( stack.size()); }                            //
    int search_streamantal() { return( stack_search.size()); }                            //
    void tidal_set_token(char *token,char *refresh);
    char *tidal_get_token() { return(tidaltoken); };                        // get token from struct
    int tidal_get_user_id();
    void clean_tidal_oversigt();
    void clean_tidal_search_oversigt();
    int gettoken();                               // TEST
    int opdatere_tidal_oversigt(char *refid);                             // update from db from refid - if refid=0 then from root.
    int tidal_get_user_playlists(bool force,int startoffset);
    char *get_device_id(int nr) { return(tidal_device[nr].id); };         // get active dev id
    char *get_device_name(int nr) { return(tidal_device[nr].name); };     // get active dev id

    // check if done
    int tidal_do_we_play();                                               // Do we play song now
    int tidal_pause_play();                                               // Pause
    int tidal_resume_play();                                              // resume play
    int tidal_last_play();                                                // play last song
    int tidal_next_play();                                                // play next song
    int get_tidal_playlistid();
    // int get_tidal_search_playlistid();
    const char *get_tidal_name(int nr);                                   // get record name
    const char *get_tidal_playlistid(int nr);                             // get id to play
    const char *get_tidal_search_playlistid(int nr);                      // get id to play for search
    int tidal_refresh_token();
    int tidal_get_playlist(const char *playlist,bool force,bool create_playlistdb);       // get playlist name info + songs info and update db
    // void show_tidal_oversigt(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected);
    // void show_tidal_search_oversigt(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected,char *searchstring);

    // not in use
    int auth_device_authorization();
    const char *tidal_aktiv_song_name() { if (tidal_aktiv_song_antal>0) return(tidal_aktiv_song[tidal_aktiv_song_nr].song_name.c_str()); else return(nullptr); };                       //
    const char *tidal_aktiv_artist_name() { if (tidal_aktiv_song_antal>0) return(tidal_aktiv_song[tidal_aktiv_song_nr].artist_name.c_str()); else return(nullptr); };                   // aktiv sang som spilles
    const char *tidal_aktiv_song_release_date() { if (tidal_aktiv_song_antal>0) return( tidal_aktiv_song[tidal_aktiv_song_nr].release_date.c_str()); else return(nullptr); };
    const char *tidal_aktiv_album_name(int nr) { if (tidal_aktiv_song_antal>0) return( tidal_aktiv_song[nr].album_name.c_str()); else return(nullptr); };
    bool tidal_set_aktiv_song(int nr) { tidal_aktiv_song_nr=nr; return(true); }
    GLuint get_tidal_aktiv_cover_image() { if (tidal_aktiv_song_antal>0) return(tidal_aktiv_song[tidal_aktiv_song_nr].cover_image); else return(0); };
    void set_tidal_aktiv_cover_image(GLuint img) { tidal_aktiv_song[tidal_aktiv_song_nr].cover_image=img; };
    const char *tidal_aktiv_cover_image_url() { if (tidal_aktiv_song_antal>0) return(tidal_aktiv_song[0].cover_image_url.c_str() ); else return(0); };  // Only use icon 0 
    // new
    int get_aktiv_played_song() { return(tidal_aktiv_song_nr); };
    int total_aktiv_songs() { return(tidal_aktiv_song_antal); };                                                          // # of songs in playlist

    // return type playlist
    int get_tidal_type(int nr) { if ( nr < antal ) return(stack[nr].type); else return(0); }
    int search_get_tidal_type(int nr) { if ( nr < antal ) return(stack_search[nr].type); else return(0); }
    GLuint get_texture(int nr) { if ( nr < antal ) return(stack[nr].textureId); else return(0); }
    const char *get_tidal_textureurl(int nr) { if ( nr < antal ) return(stack[nr].feed_gfx_url.c_str()); else return(0); }
    const char *search_get_tidal_textureurl(int nr) { if ( nr < antal ) return(stack_search[nr].feed_gfx_url.c_str()); else return(0); }
    const char *get_tidal_feed_showtxt(int nr) { if ( nr < stack.size()) return(stack[nr].feed_showtxt.c_str()); else return(0); }
    const char *search_get_tidal_feed_showtxt(int nr) { if ( nr < stack_search.size()) return(stack_search[nr].feed_showtxt.c_str()); else return(0); }
    const char *get_tidal_feed_artistname(int nr) { if ( nr < antal ) return(stack[nr].feed_artist.c_str()); else return(0); }
    const char *search_get_tidal_feed_artistname(int nr) { if ( nr < antal ) return(stack_search[nr].feed_artist.c_str()); else return(0); }

    int get_tidal_feed_nr_of_songs(int nr) { if ( nr < antal ) return(stack[nr].numberOfTracks); else return(-1); }
    int search_get_tidal_feed_nr_of_songs(int nr) { if ( nr < antal ) return(stack_search[nr].numberOfTracks); else return(-1); }
  
    // char *get_tidal_artistname(int nr) { if ( nr < antal ) return(tidal_aktiv_song[nr].artist_name ); else return(0); }
    const char *get_tidal_artistname(int nr) {if ( nr < tidal_aktiv_song.size()) return(tidal_aktiv_song[nr].artist_name.c_str()); else return(0); }
   
    const char *get_tidal_playurl(int nr) { if ( nr < antal ) return(tidal_aktiv_song[nr].playurl.c_str() ); else return(0); }

    char *get_active_device_id() { return(tidal_device[active_tidal_device].id); };   // get active dev id
    void process_value_playlist(json_value* value, int depth,int x);
    void process_object_playlist(json_value* value, int depth);
    void process_array_playlist(json_value* value, int depth);
    int get_playlist_from_file(char *filename);                                                     // read/import playlists from file
    //  in use from here and down.
    // download album json file by artist id
    int tidal_get_album_by_artist(char *artistid);
    // download albums items
    int tidal_get_album_items(char *albumid);
    // download all albums by artist id
    // int tidal_get_artistalbums_all_albums(char *artistid,bool force);

    int opdatere_tidal_oversigt_searchtxt(char *keybuffer,int type);
    int opdatere_tidal_oversigt_searchtxt_online(char *keybuffer,int type);
    void set_textureloaded(bool set);                                               // set flag for textures loaded
    int save_tidal_oversigt_playlists(char *playlistfilename,int tidalknapnr);
    bool delete_record_in_view(long tidalknapnr);
    int get_users_playlist_plus_favorite(bool cleandb);
    void set_tidal_playing_flag(bool flag);    
    bool get_tidal_playing_flag();
    int get_artist_from_file(char *filename, bool update_start_playlist,bool updatedb,bool search_artist_name); // load artis playlists in db
    int tidal_play_now_album(char *playlist_song,int tidalknapnr,bool now);                                  // play album
    int tidal_play_now_search_album(char *playlist_song,int tidalknapnr,bool now);                           // play album
    int tidal_play_now_song(char *playlist_song,int tidalknapnr,bool now);                                   // play song
    int load_tidal_iconoversigt();                                                                           // load all icons
    int get_access_token(char *loginbase64);                                                                 // get token
    int get_users_album(char *albumid);                                                                      // download json file for album id
    int tidal_download_image(char *imgurl,char *filename);

    void set_tidal_feed_showtxt(char *name,int nr) { stack[nr].feed_showtxt=name; }
    void set_tidal_feed_artistname(char *name,int nr) { stack[nr].feed_artist=name; }
    void set_tidal_feed_name(char *name,int nr) { stack[nr].feed_name=name; }
    void set_tidal_feed_desc(char *name,int nr) { stack[nr].feed_desc=name; }
    void set_tidal_feed_gfx_url(char *name,int nr) { stack[nr].feed_gfx_url=name; }
    void set_tidal_feed_release_date(char *name,int nr) { stack[nr].feed_release_date=name; }
    void set_tidal_playlistid(char *name,int nr) { stack[nr].playlistid=name; }

    int opdatere_tidal_userCollections(char *uid);
    int opdatere_tidal_userCollections2(char *uid);
    void show_setup_tidal();
    void clear_tidal_aktiv_songlist();
    std::string get_artist_cover_image(char *albumid);
    
    void setup_tidal_start_entry();

    int get_artist_from_file_and_update_for_editor(char *filename);
    int save_tidal_artistlist(char *filename);

    void onScroll(float delta) { scrollVel += delta * accel; }

    // void draw_tidal_item(int x, int y,int ii,GLuint normal_icon,GLuint empty_icon, int stream_key_selected);
    // void show_tidal_oversigt(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected);
    void draw_tidal_search_item(int x, int y,int ii,GLuint normal_icon,GLuint empty_icon, int stream_key_selected);
    void show_tidal_search_oversigt(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected,std::string searchstring);
    int update_playlist_playcount(const char *playid);
    int antal_in_playlist() { return tidal_aktiv_song.size(); }
    int delete_stack_element(int nr);
    bool tidalIntroStarted = false;
    bool tidalIntroFinished = false;
    float tidalIntroScrollStart = 0.0f;
    std::chrono::steady_clock::time_point tidalIntroStart;
    void draw_tidal_item(float x, float y, int ii,GLuint normal_icon,GLuint empty_icon,int stream_key_selected,float introProgress = 1.0f);
    void show_tidal_oversigt1(GLuint normal_icon,GLuint song_icon,GLuint empty_icon,GLuint backicon,int sofset,int stream_key_selected);

};

#endif

int tidal_sqldb_callback(void *data, int argc, char **argv, char **azColName);
bool checkartistdbexist();
std::string getArtistName(const std::string& json);
void drawLinesOfTextfont(MFont *font,const std::string& text, float x, float y, float scale,int maxWidth,int maxlines,int color,bool center);
