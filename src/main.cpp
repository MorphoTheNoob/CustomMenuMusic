
{
    "geode": "6.1.0",
    "gd": {
        "win": "2.2091",
        "mac": "2.2091",
        "android": "2.2091",
        "ios": "2.2091"
    },
    "id": "morphoyt.custom-menu-music",
    "name": "Custom Menu Music",
    "version": "v1.0.0",
    "developer": "MorphoYT",
    "description": "Customize Geometry Dash menu music with local audio files and Newgrounds songs.",
    "tags": [
        "music",
        "customization",
        "utility"
    ],
    "settings": {
        "music-title": {
            "type": "title",
            "name": "Music Settings"
        },
        "enabled": {
            "type": "bool",
            "name": "Enable Custom Music",
            "default": true
        },
        "local-file": {
            "type": "file",
            "name": "Local Music File",
            "description": "Choose an audio file.",
            "default": "",
            "control": {
                "dialog": "open",
                "filters": [
                    {
                        "files": ["*.mp3", "*.ogg", "*.wav"],
                        "description": "Audio files"
                    }
                ]
            }
        },
        "song-id": {
            "type": "string",
            "name": "Newgrounds Song ID",
            "description": "Enter a Newgrounds song ID.",
            "default": "",
            "filter": "0123456789"
        }
    }
}
