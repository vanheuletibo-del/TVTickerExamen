// Voorkomt dat het headerbestand meerdere keren wordt verwerkt.(include guard)
#ifndef MIJNTICKER_H
#define MIJNTICKER_H

// Maakt de standaard Arduino-functies zoals millis() beschikbaar.
#include <Arduino.h>

// Maakt een eigen klasse met de naam MijnTicker.
class MijnTicker {
// Alleen rechtstreeks toegankelijk binnen deze klasse.
private:
    // Bewaart de tijd tussen twee callbackuitvoeringen.
    unsigned long _delay;
    // Bewaart de wachttijd voor de eerste uitvoering.
    unsigned long _opstartDelay;
    // Bewaart het tijdstip van de laatste uitvoering
    // of het tijdstip waarop attach() werd aangeroepen.
    unsigned long _vorigeTijd;
    // Onthoudt of de callbackfunctie nog voor het eerst moet worden uitgevoerd.
    bool _eersteKeer;

    // Functiepointer die het adres van de callbackfunctie bewaart.
    // void = geen retourwaarde.
    // * = pointer.
    // _callback = naam van de functiepointer.
    // () = geen parameters.
    void (*_callback)();

// Methoden die ook buiten de klasse toegankelijk zijn.
public:
    // Constructor die het interval en de opstartvertraging ontvangt.
    // De standaardwaarde van de opstartvertraging is 0 ms.
    MijnTicker(unsigned long interval, unsigned long opstartDelay = 0);

    // Ontvangt een functiepointer om de callbackfunctie te koppelen.
    // Zowel attach als de callback geven geen waarde terug.
    void attach(void (*callback)());
    // Koppelt de callbackfunctie los van de timer.
    void detach();
    // Past de tijd tussen twee callbackuitvoeringen aan.
    // interval bevat de nieuwe wachttijd in milliseconden.
    void setDelay(unsigned long interval);
    // Controleert of de wachttijd verstreken is.
    // Voert indien nodig de callbackfunctie uit.
    void handle();
};

// Sluit de include guard af.
#endif
