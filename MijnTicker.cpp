// Voegt de declaraties van onze zelfgemaakte klasse toe.
#include "MijnTicker.h"

// Constructor van de klasse MijnTicker.
// :: geeft aan dat de constructor bij deze klasse hoort.
MijnTicker::MijnTicker(unsigned long interval, unsigned long opstartDelay) {
    // Slaat het meegegeven interval op.
    _delay = interval;
    // Slaat de meegegeven opstartvertraging op.
    _opstartDelay = opstartDelay;
    // Initialiseert het vorige tijdstip op 0.
    _vorigeTijd = 0;
    // Zorgt dat bij de eerste uitvoering de opstartdelay gebruikt wordt.
    _eersteKeer = true;
    // Initialiseert de functiepointer zonder gekoppelde functie.
    _callback = nullptr;
}

// Ontvangt een functiepointer als parameter.
void MijnTicker::attach(void (*callback)()) {
    // Slaat het ontvangen functieadres op in de private functiepointer.
    _callback = callback;
    // Bewaart het huidige tijdstip als nieuw startpunt.
    _vorigeTijd = millis();
    // Zorgt dat de opstartvertraging opnieuw gebruikt wordt.
    _eersteKeer = true;
}

// Methode detach() behoort tot de klasse MijnTicker.
void MijnTicker::detach() {
    // Zet de functiepointer op nullptr, zodat er geen functie gekoppeld is.
    _callback = nullptr;
}

// Methode om het interval tijdens het programma aan te passen.
void MijnTicker::setDelay(unsigned long interval) {
     // Slaat het nieuwe interval op in de private variabele.
    _delay = interval;
}

// Methode van MijnTicker die de tijd controleert
// en indien nodig de callbackfunctie uitvoert.
void MijnTicker::handle() {
    // Als er geen callbackfunctie gekoppeld is,
    // wordt handle() onmiddellijk verlaten.
    if (_callback == nullptr) return;

    // Slaat de huidige tijd in milliseconden op.
    unsigned long nu = millis();
    // Gebruikt de gewone delay als wachttijd.
    unsigned long wachttijd = _delay;

    // Controleert of het de eerste uitvoering is.
    if (_eersteKeer) {
         // Gebruikt de opstartvertraging in plaats van de gewone delay.
        wachttijd = _opstartDelay;
    }

    if (nu - _vorigeTijd >= wachttijd) {
        _vorigeTijd = nu;
        _eersteKeer = false;
        _callback();
    }
}
