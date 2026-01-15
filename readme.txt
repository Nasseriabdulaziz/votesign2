==============================================================================
MANUEL DU SYSTÈME DE VOTE ÉLECTRONIQUE MIRATH
Version 3.0 - Système de Signature Post-Quantique
==============================================================================

SOMMAIRE
1. Introduction
2. Principe de Fonctionnement
3. Installation et Configuration
4. Mode d'Emploi : Interface Électeur
5. Mode d'Emploi : Interface Administrateur
6. Sécurité et Confidentialité
7. Dépannage
8. Annexes Techniques

==============================================================================
1. INTRODUCTION
==============================================================================

Le Système de Vote Électronique Mirath est une application de vote sécurisée
utilisant le schéma de signature post-quantique Mirath. Ce système garantit :

• La confidentialité des votes
• L'intégrité du scrutin
• L'authentification des électeurs
• La vérification cryptographique
• La résistance aux attaques quantiques

Caractéristiques principales :
✅ Signature cryptographique post-quantique
✅ Anonymisation des votes
✅ Double interface (électeur/administrateur)
✅ Vérification en temps réel
✅ Export sécurisé des données
✅ Journalisation complète

==============================================================================
2. PRINCIPE DE FONCTIONNEMENT
==============================================================================

2.1 Architecture Cryptographique

Le système utilise le schéma Mirath, basé sur des problèmes de réseau :

• Clé secrète : vecteur s de petite norme
• Clé publique : matrice A et vecteur b = A·s mod q
• Signature : génération d'un challenge c et masque y, calcul de z = y + s·c
• Vérification : vérification que A·z = b·c (mod q) avec tolérance

2.2 Flux du Vote

1. Enregistrement électeur → Génération de clés
2. Authentification → Vérification des droits
3. Sélection candidat → Création du bulletin
4. Signature → Calcul cryptographique
5. Vérification → Validation immédiate
6. Enregistrement → Stockage sécurisé

2.3 Anonymisation

Pour protéger le secret du vote :
• Les administrateurs ne voient pas le choix des électeurs
• Les électeurs sont identifiés par un hash SHA256
• Seuls l'ID du bulletin et la clé publique sont visibles

==============================================================================
3. INSTALLATION ET CONFIGURATION
==============================================================================

3.1 Prérequis

• Python 3.8 ou supérieur
• Bibliothèque NumPy
• Système d'exploitation : Windows, macOS ou Linux

3.2 Installation

Étape 1 : Vérifier Python
    python --version

Étape 2 : Installer NumPy
    pip install numpy

Étape 3 : Télécharger l'application
    • Copier le fichier votesing2.py
    • Placer dans un répertoire approprié

Étape 4 : Lancer l'application
    python votesing2.py

3.3 Configuration Initiale

• Premier lancement : tests automatiques
• Génération du mot de passe administrateur
• Initialisation du système cryptographique

==============================================================================
4. MODE D'EMPLOI : INTERFACE ÉLECTEUR
==============================================================================

4.1 Connexion

1. Lancez l'application
2. Sélectionnez "Interface Électeur"
3. Entrez votre identifiant électeur
4. Cliquez sur "Se connecter"

4.2 Inscription (première connexion)

Si non enregistré :
1. Cliquez sur "S'inscrire"
2. Entrez votre nom complet
3. Les clés cryptographiques sont générées automatiquement
4. Recevez une confirmation

4.3 Vérification du Statut

Pour vérifier votre statut :
1. Entrez votre identifiant
2. Cliquez sur "Vérifier statut"
3. Consultez les informations :
   • Nom et ID
   • Statut de vote
   • Clés disponibles
   • Éligibilité

4.4 Procédure de Vote

1. Authentifiez-vous
2. Sélectionnez un candidat (boutons radio)
3. Cliquez sur "VOTER"
4. Confirmez votre choix
5. Recevez le reçu avec :
   • ID du bulletin
   • Horodatage
   • Statut de vérification

4.5 Vérification du Vote

Après avoir voté :
• Consultez les détails de la signature
• Vérifiez l'ID de votre bulletin
• Déconnectez-vous pour sécurité

4.6 Fonctions Avancées

• Test signature : vérifie le système cryptographique
• Voir signature : affiche les détails cryptographiques
• Journal système : consultez les logs

==============================================================================
5. MODE D'EMPLOI : INTERFACE ADMINISTRATEUR
==============================================================================

5.1 Authentification

Mot de passe par défaut : SecureAdmin123!
Pour changer : bouton "Changer mot de passe"

5.2 Onglets Principaux

⚙️ CONFIGURATION
• Ajouter/supprimer des candidats
• Démarrer/arrêter l'élection
• Tester le système

👥 ÉLECTEURS
• Enregistrer de nouveaux électeurs
• Consulter la liste des électeurs
• Vérifier les clés cryptographiques

🗳️ VOTES (ANONYMES)
• Vérifier tous les votes
• Calculer les résultats
• Exporter votes anonymes
• Consulter détails anonymisés

🔍 AUDIT
• Vérifier l'intégrité du système
• Audit complet
• Tests cryptographiques

📊 STATISTIQUES
• Participation en temps réel
• Validité des signatures
• Taux de réussite

5.3 Gestion des Candidats

Pour ajouter un candidat :
1. Onglet Configuration
2. Entrer le nom du candidat
3. Cliquer sur "Ajouter"

Pour supprimer un candidat :
1. Sélectionner le candidat
2. Cliquer sur "Supprimer"

5.4 Supervision du Vote

• Vérifier le nombre d'électeurs enregistrés
• Suivre les votes en temps réel
• Contrôler la validité des signatures
• Générer des statistiques

5.5 Audit et Vérification

Vérification des votes :
1. Cliquer sur "Vérifier tous les votes"
2. Consulter les résultats
3. Examiner les détails

Audit complet :
1. Onglet Audit
2. Cliquer sur "Audit complet"
3. Analyser le rapport

5.6 Export des Données

Export anonyme :
1. Onglet Votes
2. Cliquer sur "Exporter votes anonymes"
3. Choisir l'emplacement

Fichier généré :
• votes_anonymes_AAAAMMJJ_HHMMSS.json
• Données anonymisées uniquement
• Métadonnées d'audit

==============================================================================
6. SÉCURITÉ ET CONFIDENTIALITÉ
==============================================================================

6.1 Garanties de Sécurité

✅ SECRET DU VOTE
   • Les administrateurs ne voient pas les choix
   • Les électeurs sont anonymisés
   • Seul l'électeur connaît son vote

✅ INTÉGRITÉ
   • Signatures cryptographiques
   • Vérification en temps réel
   • Protection contre la modification

✅ AUTHENTICITÉ
   • Clés uniques par électeur
   • Vérification des droits
   • Protection contre le vote multiple

✅ NON-RÉPUDIATION
   • Chaque vote est signé
   • Preuve cryptographique
   • Horodatage certifié

✅ VÉRIFIABILITÉ
   • Audit possible
   • Vérification indépendante
   • Transparence contrôlée

6.2 Mesures de Protection

• Génération automatique des clés
• Cache de vérification optimisé
• Nettoyage sécurisé des données
• Journalisation complète
• Protection par mot de passe admin

6.3 Confidentialité des Données

Ce que voient les administrateurs :
• ID du bulletin (ex: BALLOT_A1B2C3D4)
• Hash de l'électeur (ex: a1b2c3d4)
• ID de la clé publique (ex: KEY_ABCD)
• Statut du vote (a voté/n'a pas voté)
• Validité de la signature

Ce que NE VOIENT PAS les administrateurs :
• Le choix du candidat
• L'identité réelle de l'électeur
• Le contenu du bulletin
• La clé secrète de l'électeur

==============================================================================
7. DÉPANNAGE
==============================================================================

7.1 Problèmes Courants

PROBLÈME : "Module numpy not found"
SOLUTION : pip install numpy

PROBLÈME : Interface graphique bloquée
SOLUTION : Redémarrer l'application

PROBLÈME : Erreur de vérification signature
SOLUTION : Régénérer les clés de l'électeur

PROBLÈME : Mot de passe admin oublié
SOLUTION : Supprimer le fichier admin_password.txt

PROBLÈME : Aucun candidat configuré
SOLUTION : Administrateur doit ajouter des candidats

7.2 Journalisation et Debug

Journaux disponibles :
• Interface électeur : journal système
• Interface administrateur : onglet Audit
• Console Python : messages de debug

Niveaux de log :
• INFO : informations générales
• SUCCESS : opérations réussies
• ERROR : erreurs critiques
• WARNING : avertissements

7.3 Tests Intégrés

Tests disponibles :
• Test signature : vérifie le système cryptographique
• Test système : validation complète
• Test unitaire : vérification des fonctions

Pour exécuter un test :
1. Interface électeur : bouton "Test signature"
2. Interface administrateur : onglet Audit → "Test cryptographique"

==============================================================================
8. ANNEXES TECHNIQUES
==============================================================================

8.1 Paramètres Cryptographiques

Niveaux de sécurité :
• LOW : n=64, q=3329, beta=2
• MEDIUM : n=128, q=7681, beta=3
• HIGH : n=256, q=12289, beta=4

Par défaut : MEDIUM

8.2 Structure des Données

Bulletin de vote :
{
  "ballot_id": "BALLOT_A1B2C3D4",
  "voter_id": "ELECTEUR123",
  "voter_name": "Jean Dupont",
  "candidate": "Candidat A",
  "timestamp": "2024-03-15T10:30:00",
  "election_id": "ELECTION_2024"
}

Signature :
{
  "z": [...],  # vecteur de signature
  "c": [...],  # challenge
  "y": [...],  # masque
  "message_hash": "a1b2...",
  "algorithm": "MIRATH-CORRECTED-3.0",
  "timestamp": "2024-03-15T10:30:00",
  "metadata": {...}
}

8.3 Algorithmes Utilisés

• Hachage : SHA-256
• Génération aléatoire : secrets module
• Calcul matriciel : NumPy
• Signature : schéma Mirath corrigé
• Vérification : tolérance aux erreurs

8.4 Performance

Capacités estimées :
• Électeurs : illimité (mémoire dépendante)
• Votes : illimités
• Temps de signature : < 1 seconde
• Temps de vérification : < 1 seconde
• Mémoire : ~100 Mo pour 1000 votes

8.5 Compatibilité

Systèmes d'exploitation supportés :
• Windows 10/11 (64-bit)
• macOS 10.15+
• Ubuntu 20.04+ / Debian 11+
• Autres distributions Linux

Version Python : 3.8 à 3.12

==============================================================================
CONTACT ET SUPPORT
==============================================================================

Pour toute question ou problème :

1. Consultez ce manuel
2. Vérifiez la section dépannage
3. Examinez les journaux système
4. Contactez l'équipe technique

Fonctionnalités futures prévues :
• Interface web
• Support multi-langues
• Intégration biométrique
• Votes par procuration
• Audit externe

==============================================================================
CONCLUSION
==============================================================================

Le Système de Vote Électronique Mirath offre une solution complète, sécurisée
et respectueuse de la vie privée pour les élections numériques. En combinant
la cryptographie post-quantique avec des interfaces intuitives, il garantit
des élections transparentes, vérifiables et confidentielles.

Ce système est particulièrement adapté pour :
• Les élections associatives
• Les votes d'entreprise
• Les consultations internes
• Les élections étudiantes
• Toute élection nécessitant confidentialité et intégrité

Dernière mise à jour : Mars 2024
Version : 3.0
Statut : Production Ready
