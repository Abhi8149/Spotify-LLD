#include "./MusicPlayerApplication.h"

using namespace std;

int main(){
    try{
        auto application=MusicPlayerApplication::getInstance();

        //populate library
        application->createSongInLibrary("Kesariya",  "Arijit Singh",  "/music/kesariya.mp3");
        application->createSongInLibrary("Chaiyya Chaiyya",   "Sukhwinder Singh",  "/music/chaiyya_chaiyya.mp3");
        application->createSongInLibrary("Tum Hi Ho",  "Arijit Singh",  "/music/tum_hi_ho.mp3");
        application->createSongInLibrary("Jai Ho",  "A. R. Rahman",  "/music/jai_ho.mp3");
        application->createSongInLibrary("Zinda",  "Siddharth Mahadevan",  "/music/zinda.mp3");

            // Create playlist and add songs
        application->createPlaylist("Bollywood Vibes");
        application->addSongToPlaylist("Bollywood Vibes", "Kesariya");
        application->addSongToPlaylist("Bollywood Vibes", "Chaiyya Chaiyya");
        application->addSongToPlaylist("Bollywood Vibes", "Tum Hi Ho");
        application->addSongToPlaylist("Bollywood Vibes", "Jai Ho");

        // Connect device
        application->connectAudioDevice(DeviceType::BLUETOOTH);

        //Play/pause a single song
        application->PlaySingleSong("Zinda");
        application->PauseCurrentSong("Zinda");
        application->PlaySingleSong("Zinda");  // resume

        cout << "\n-- Sequential Playback --\n";
        application-> selectPlayingStrategy(PlayStrategyType::SEQUENTIAL);
        application->loadPlaylist("Bollywood Vibes");
        application->PlayAllTracksInPlaylist();

        cout << "\n-- Random Playback --\n";
        application-> selectPlayingStrategy(PlayStrategyType::RANDOM);
        application->loadPlaylist("Bollywood Vibes");
        application->PlayAllTracksInPlaylist();

        cout << "\n-- Custom Queue Playback --\n";
        application-> selectPlayingStrategy(PlayStrategyType::CUSTOM);
        application->loadPlaylist("Bollywood Vibes");
        application->queueSongNext("Kesariya");
        application->queueSongNext("Tum Hi Ho");
        application->PlayAllTracksInPlaylist();

        cout << "\n-- Play Previous in Sequential --\n";
        application-> selectPlayingStrategy(PlayStrategyType::SEQUENTIAL);
        application->loadPlaylist("Bollywood Vibes");
        application->PlayAllTracksInPlaylist();

        application->PlayPreviouseTrackInPlaylist();
        application->PlayPreviouseTrackInPlaylist();
    }catch (const exception& error) {
        cerr << "Error: " << error.what() << endl;
    }
    return 0;
}