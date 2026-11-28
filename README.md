# gallery-manager
![C++](https://img.shields.io/badge/c%2B%2B-%2300599C.svg?style=for-the-badge&logo=cplusplus&logoColor=white)

C++ command line program to manage an art collection.

> **Note:** Made for a university class. Last modified `11.6.2025`  
> Current code has all variables and text in Croatian, might update to English later.

---

## Concepts

* Polymorphism
* Inheritance
* Encapsulation
* STL Containers

---

## Project Architecture

* **`Kolekcija` (Collection):** Main class which stores all the other classes in form of vectors and maps.
* **`Umjetnina` (Artwork):** Base class with 3 subclasses:
  * `Slika` (Painting)
  * `Skulptura` (Sculpture)
  * `DigitalniRad` (DigitalArtwork)
* **Other classes:**
  * `Umjetnik` (Artist)
  * `Ocjena` (Grade)

---

## Features & Functionality

* The program allows the user all **CRUD** (Create, Read, Update, Delete) methods for an artwork as well as adding the artist which is done separately to the artwork.
* *Note: The artist is NOT connected to the artwork, my instructions were as such.*

---

## Preview

<img width="547" height="232" alt="Start screen" src="https://github.com/user-attachments/assets/18d9637c-ad75-40cb-a7a4-66de73b49e3e" />
