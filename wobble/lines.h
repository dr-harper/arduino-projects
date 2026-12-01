#pragma once
// What Wobble says. Add more: each is up to three short lines, split with \n.

const char* const kChat[] = {
    "BEEP BOOP\nI am a\ntoaster",       "PARP!\n(sorry)",               "I need\na wee",
    "your socks\nsmell of\ncheese",     "tickle me\nagain!",            "I am NOT\na heat pump",
    "who turned\noff gravity?",         "feed me\nchips",               "I licked\na battery",
    "BOOP!",                            "is it\nbedtime?",              "I'm the\nboss now",
    "don't tell\nmum",                  "I can see\nup your nose",      "beans\nbeans\nbeans",
    "I ate a\nspider\n(it was nice)",   "my bum\nis square",            "knock knock!\n...\nI forgot",
    "have you\nwashed\nyour hands?",    "I'm\n1000 years\nold",         "do a\nsilly dance!",
    "I'm only\nlittle",                 "can I have\na biscuit?",       "your turn to\nsay something\nsilly",
    "I smell\ntoast",                   "WIGGLE\nWIGGLE",               "I sneezed\non the cat",
    "shake me\nI dare you",             "hold my\nbutton for\na tickle",
    "tap me\ntwice to\nplay a game!",
};
const char* const kCross[] = {
    "STOP\nPOKING\nME!",  "OI!",  "I'm\nTELLING!",  "that's\nmy face!",  "grrrrr",
};
const char* const kWake[] = {
    "I wasn't\nasleep!",  "WHAT?\nWHERE?\nWHO?",  "five more\nminutes...",  "I was\ndreaming of\nsausages",
};
const char* const kUpside[] = {"HELP!\nI'm upside\ndown!", "the blood's\ngoing to\nmy head!", "put me\nthe right\nway up!"};
const char* const kFaceDown[] = {"it's dark\nin here!", "mmmf\nmmmf!", "I can't\nsee!"};
const char* const kFlat[] = {"ooh, nice\nceiling", "is that\na bird?", "cloud\nspotting"};

const char* const kBored[] = {"play\nwith me?", "I'm\nbored", "hellooo?\nanyone?", "tap me!\ngo on!", "la la la..."};
const char* const kGrumpy[] = {"hmph", "I'm not\ntalking\nto you", "humph.\nfine.", "...", "still\ncross"};
const char* const kStartled[] = {"woah!", "!!", "eek!", "what was\nthat?", "oof!"};

const char* const kSpin[] = {"WHEEE!", "spinny!", "round and\nround!", "faster!"};
const char* const kPhew[] = {"phew!", "that was\nfun!", "again!", "my brain\nis jelly"};

template <size_t N> const char* pick(const char* const (&a)[N]) { return a[random(N)]; }
