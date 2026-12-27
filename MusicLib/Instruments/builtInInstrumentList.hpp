/**
 * Built-in melodic instrument names and their collection memberships.
 *
 * The GM voices are shared by all four collections. Other catalog voices
 * remain distinct unless their equivalence is established. X defines a
 * canonical instrument; A reuses its ID in another collection, retaining the
 * original name and position within that collection.
 * Names are based on the jzz-midi-gm 1.4.1 catalog, with corrections from
 * the GM2 specification and the Roland SC-8850 sound list:
 *
 * MIT License
 * 
 * Copyright (c) 2018-25 Jazz-Soft
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 **/
#pragma once

/// Built-in melodic instrument list macro, which defines instrument identifiers and
/// associates instruments with collections.
/// Since some instruments may belong to multiple collections, two forms are used:
/// * X defines an instrument identifier.
/// * A associates an existing instrument ID with another collection.
#define BW_BUILT_IN_INSTRUMENTS(X, A) \
    /* GM */ \
    X(AcGrPi, "Acoustic Grand Piano", "07465e58-f9ea-4329-81e5-6cb518a5f2a8", All) \
    X(BrAcPi, "Bright Acoustic Piano", "6f12825a-2488-4c43-a07b-ef98de1c7b96", All) \
    X(ElGrPi, "Electric Grand Piano", "ca812b0c-14c1-431d-ae2e-d3a261ae759b", All) \
    X(HoToPi, "Honky-tonk Piano", "50cded69-3497-49c3-9c34-2ac720757947", All) \
    X(ElePi1, "Electric Piano 1", "b5180d32-8101-45f5-9995-3330e1ba3fed", All) \
    X(ElePi2, "Electric Piano 2", "3bf679ad-1754-4493-a56a-5ef6fbbb6f98", All) \
    X(Harpsi, "Harpsichord", "2831b425-08a1-49ae-9c3a-69e700399b13", All) \
    X(Clavin, "Clavinet", "4c53d8b6-9c66-4e70-a17f-588ab8fd0ef1", All) \
    X(Celest, "Celesta", "fd3344bc-6e6d-48a3-b718-4551a9936441", All) \
    X(Glocke, "Glockenspiel", "c5adacc2-d77a-4684-afc3-bba449476ad8", All) \
    X(MusBox, "Music Box", "a72b8856-aa7c-4759-ad2a-342e0e666ded", All) \
    X(Vibrap, "Vibraphone", "0bd42104-3d1b-4601-bcd6-003c631eb507", All) \
    X(Marimb, "Marimba", "afa89cab-a121-4b5c-a6e7-ea1b8b893d65", All) \
    X(Xyloph, "Xylophone", "a6f47440-d3e9-49d1-9bde-eb1925fadb1d", All) \
    X(TubBel, "Tubular Bells", "956524c2-3291-43fd-a6a8-31df0aae525a", All) \
    X(Dulcim, "Dulcimer", "776358b8-e674-4220-816e-2182309e30fa", All) \
    X(DraOrg, "Drawbar Organ", "b8acd351-bd86-43a3-abeb-e341d91c18bf", All) \
    X(PerOrg, "Percussive Organ", "e9c08ddd-0d21-41d2-a289-a18be3cdc35d", All) \
    X(RocOrg, "Rock Organ", "548482dd-e67a-435f-86ac-c7c37a3f0df7", All) \
    X(ChuOrg, "Church Organ", "3b8dd63a-dd2c-42ea-b3a3-b9d66b36e3d1", All) \
    X(ReeOrg, "Reed Organ", "9438c7b4-c452-461e-960e-5393f523a6e5", All) \
    X(Accord, "Accordion", "381d389a-3290-4ca5-beee-b93ddfceade5", All) \
    X(Harmon, "Harmonica", "4aaed20b-cf5c-45e6-a372-553f5f4367a3", All) \
    X(TanAcc, "Tango Accordion", "19130bea-45fc-4b8e-905d-869fe8ec2ed9", All) \
    X(AcGuNy, "Acoustic Guitar (nylon)", "bbad0df2-0cf4-411c-a99e-c6c33a19590c", All) \
    X(AcGuSt, "Acoustic Guitar (steel)", "2e786945-98a2-49f5-a512-425e5f421c22", All) \
    X(ElGuJa, "Electric Guitar (jazz)", "d1113f6b-0de6-4911-8a5c-f9dbdac58dfa", All) \
    X(ElGuCl, "Electric Guitar (clean)", "32180261-9051-4b87-b7bb-8245475ce4cf", All) \
    X(ElGuMu, "Electric Guitar (muted)", "58ada691-c077-4e41-b404-b4e2ec4a1e1d", All) \
    X(OveGui, "Overdriven Guitar", "818065e1-44ee-4b12-83ee-4aa119df2588", All) \
    X(DisGui, "Distortion Guitar", "f4bc9e76-98d8-4720-9799-3b366dde4679", All) \
    X(GuiHar, "Guitar Harmonics", "b7cf4ba3-ca48-449a-b334-e7de58cd7b6e", All) \
    X(AcoBas, "Acoustic Bass", "d03cbd3a-1965-4564-8862-d11f2f07eebd", All) \
    X(ElBaFi, "Electric Bass (finger)", "216a5262-c4dd-4133-b813-9c50e45f6be3", All) \
    X(ElBaPi, "Electric Bass (pick)", "641e66a7-0656-40d2-96a3-b720bef5a143", All) \
    X(FreBas, "Fretless Bass", "ab576a06-191c-4e8f-8472-b12ed4471c4f", All) \
    X(SlaBa1, "Slap Bass 1", "8ddac78e-e885-4023-b3de-62f22bde34ac", All) \
    X(SlaBa2, "Slap Bass 2", "6da6233e-e0ce-4013-bc30-9b5dc17bd7c8", All) \
    X(SynBa1, "Synth Bass 1", "cbe7b62a-455e-484b-a89c-399c552fe7b0", All) \
    X(SynBa2, "Synth Bass 2", "d38e0774-e977-4f8c-bfcf-7f6284cf884b", All) \
    X(Violin, "Violin", "3bccdb80-40ca-404c-8a6f-3add5ca14b60", All) \
    X(Viola, "Viola", "08842837-856e-4da4-ba45-bf02ce754ccf", All) \
    X(Cello, "Cello", "e8aadd56-d89d-49e7-812d-fc77c860810d", All) \
    X(Contra, "Contrabass", "586d255d-39a9-42b8-98a2-7eb19f758d1c", All) \
    X(TreStr, "Tremolo Strings", "b72c417b-0e89-4cc6-a3e7-4461d2447bf7", All) \
    X(PizStr, "Pizzicato Strings", "1d4fba93-c38b-4c77-9149-8589a3b9765d", All) \
    X(OrcHrp, "Orchestral Harp", "7428e897-e409-436a-bf11-7f52df3f2bf3", All) \
    X(Timpan, "Timpani", "9d120bfd-67b5-45f4-94e3-6a53edffbe4f", All) \
    X(StrEn1, "String Ensemble 1", "8fc396bd-d394-4b53-8b19-4a2d67ec995d", All) \
    X(StrEn2, "String Ensemble 2", "9d743b42-c675-4e9f-be37-bc353a50381a", All) \
    X(SynSt1, "Synth Strings 1", "6a731926-3502-42b0-a58c-cd424f4b5f85", All) \
    X(SynSt2, "Synth Strings 2", "b7b43716-b273-468a-9a6c-9d32e21a1226", All) \
    X(ChoAah, "Choir Aahs", "e852da5a-685e-4443-a21d-738a37925d53", All) \
    X(VoiOoh, "Voice Oohs", "7afd3bcd-8f93-4fd3-b5c3-59b6b46d2a6c", All) \
    X(SynCho, "Synth Choir", "722c5529-2d74-4a38-8946-99c4dcbf84f4", All) \
    X(OrcHit, "Orchestra Hit", "36e196a9-e7cd-468d-9136-0158ab3ca37a", All) \
    X(Trumpe, "Trumpet", "b8b1fd12-8d92-4358-a213-98680adbbe46", All) \
    X(Trombo, "Trombone", "4a0acaee-7cf6-413e-b164-6fc58a55023f", All) \
    X(Tuba, "Tuba", "646abe05-12b7-4da0-9d30-9395d2a193b0", All) \
    X(MutTru, "Muted Trumpet", "b00973f7-515f-4a86-b8fe-8cc774d68160", All) \
    X(FreHor, "French Horn", "54486b40-70d4-48e6-9aa2-c7eeb49dfcb4", All) \
    X(BraSec, "Brass Section", "f01fefce-dced-4d8c-ba18-1fa0077fff1c", All) \
    X(SynBr1, "Synth Brass 1", "603b040d-3c9a-455d-9e2c-46df15e19438", All) \
    X(SynBr2, "Synth Brass 2", "0e1d0f39-7976-4b50-be50-5a6868fc725c", All) \
    X(SopSax, "Soprano Sax", "c3c90efd-8a12-41a1-9f8b-15f8e81896d9", All) \
    X(AltSax, "Alto Sax", "0df2a803-3f2c-47e6-854f-121778d6babe", All) \
    X(TenSax, "Tenor Sax", "4c6f29ef-8bd0-4d17-b540-0f9886f67d8f", All) \
    X(BarSax, "Baritone Sax", "c38f85b8-3e18-4e4e-a422-732f2c37f0dc", All) \
    X(Oboe, "Oboe", "a22b4f9c-8de2-49d3-9eeb-deb6a507be08", All) \
    X(EngHor, "English Horn", "f06154e5-2e45-43c9-93cb-13a5d0067d1b", All) \
    X(Bassoo, "Bassoon", "d153af4b-203e-44c9-a574-8f90173399bb", All) \
    X(Clarin, "Clarinet", "cd360b36-1ac5-484d-bd4a-18c98f551267", All) \
    X(Piccol, "Piccolo", "fd31c02b-051a-4468-8151-5397383e46ca", All) \
    X(Flute, "Flute", "cdc248dd-51d0-4742-90eb-76e01cbe5a93", All) \
    X(Record, "Recorder", "3db706a8-d0d6-46f4-b26d-fe306ac35373", All) \
    X(PanFlu, "Pan Flute", "d1e44a6e-49a6-401b-93af-a90ab3a22615", All) \
    X(BloBot, "Blown Bottle", "1d1d8123-0f36-456d-81de-2cfd71b6be3a", All) \
    X(Shakuh, "Shakuhachi", "2f08de90-b77d-40fe-b93f-bd65b54882dd", All) \
    X(Whistl, "Whistle", "5638d07f-8d0f-4882-aecb-647002984ed8", All) \
    X(Ocarin, "Ocarina", "d43a12ff-50a5-4601-a09f-ed09b7f076bb", All) \
    X(Lea1Sq, "Lead 1 (square)", "e7bdee8b-077f-4877-9a50-883020a2a840", All) \
    X(Lea2Sa, "Lead 2 (sawtooth)", "197bcfc1-95ee-4476-9bc5-12cfbe76eee8", All) \
    X(Lea3Ca, "Lead 3 (calliope)", "8b2e9c76-8dae-4be7-8f9e-dff9c641a2ef", All) \
    X(Lea4Ch, "Lead 4 (chiff)", "c36e6252-cf91-4427-ad79-5acb8e25c741", All) \
    X(Lea5Ch, "Lead 5 (charang)", "920f40fe-0be1-4709-870c-5e95f4e58873", All) \
    X(Lea6Vo, "Lead 6 (voice)", "ecedd282-0e52-49cf-892f-599dd88a65b1", All) \
    X(Lea7Fi, "Lead 7 (fifths)", "617ffee2-5242-4c7f-b1b8-68553f61adab", All) \
    X(Le8BaL, "Lead 8 (bass + lead)", "47730675-bbf0-4862-b902-7ad5d295465c", All) \
    X(Pa1NeA, "Pad 1 (new age)", "8c2b5c8e-8e30-41f8-a4d0-8ab06ac10e64", All) \
    X(Pad2Wa, "Pad 2 (warm)", "42b69649-30a1-4ebd-ab97-cd7e8ad6ef06", All) \
    X(Pad3Po, "Pad 3 (polysynth)", "768e9bb6-320a-419d-b8ff-77432718a435", All) \
    X(Pad4Ch, "Pad 4 (choir)", "1442d7d6-3e44-499f-bb4b-cb007974c250", All) \
    X(Pad5Bo, "Pad 5 (bowed)", "a45cc8ad-e325-4f12-9842-3501a77391bb", All) \
    X(Pad6Me, "Pad 6 (metallic)", "486ab617-e737-448c-b7e3-3b1a6c57c191", All) \
    X(Pad7Ha, "Pad 7 (halo)", "96777c9c-ef5c-4b64-9dc3-108688a9624d", All) \
    X(Pad8Sw, "Pad 8 (sweep)", "286e7451-04f3-4b4f-973c-f03f606fe188", All) \
    X(FX1Rai, "FX 1 (rain)", "214efa89-1303-4b27-879d-2496d7ae29e9", All) \
    X(FX2Sou, "FX 2 (soundtrack)", "a6a26bdd-587e-4f45-b855-1b14ef14ae55", All) \
    X(FX3Cry, "FX 3 (crystal)", "2128162b-fc3e-408f-9bc1-8b88a0efbbc0", All) \
    X(FX4Atm, "FX 4 (atmosphere)", "310d0b96-0dba-4287-aa17-c85da40f03cc", All) \
    X(FX5Bri, "FX 5 (brightness)", "bd57451a-721d-4713-b69f-1d79cea37175", All) \
    X(FX6Gob, "FX 6 (goblins)", "dbebf981-49d5-426d-9ae3-3d248d041395", All) \
    X(FX7Ech, "FX 7 (echoes)", "32b0586c-67cd-4552-93bb-68131b26658c", All) \
    X(FX8ScF, "FX 8 (sci-fi)", "aee50736-51b9-4fd6-b99c-ea428b82c0e2", All) \
    X(Sitar, "Sitar", "4bdaa7f8-7c54-48f9-b4e4-f45551ed496e", All) \
    X(Banjo, "Banjo", "55b2583d-f355-41fd-93d0-5ba540bcf21e", All) \
    X(Shamis, "Shamisen", "cef854e1-0248-4003-b2df-02409ee81e65", All) \
    X(Koto, "Koto", "7162703e-5cdc-4f1d-84bc-bd56db6ec45a", All) \
    X(Kalimb, "Kalimba", "499c0212-dbfe-4c7a-b3dd-92436f032570", All) \
    X(Bagpip, "Bagpipe", "5bf846b5-883a-4146-834b-436b53ec79e7", All) \
    X(Fiddle, "Fiddle", "6f81d044-802d-45da-84c6-e1156abd54d9", All) \
    X(Shanai, "Shanai", "3b924757-f6b4-475e-b845-2ef4b1cf9e2e", All) \
    X(TinBel, "Tinkle Bell", "f566569f-9a85-4b95-bf39-7b6c05ee2655", All) \
    X(Agogo, "Agogo", "8859dab3-5620-4272-9c70-88fa1d74c393", All) \
    X(SteDru, "Steel Drums", "0c258570-76e0-4e84-b607-de790a898b5e", All) \
    X(Woodbl, "Woodblock", "f108f13a-9a82-4786-b52c-80f659b26aab", All) \
    X(TaiDru, "Taiko Drum", "11f28843-4bba-4602-8bb7-64993dce7e47", All) \
    X(MelTom, "Melodic Tom", "d154df03-40f3-44fa-a6f2-4cac2266fd56", All) \
    X(SynDru, "Synth Drum", "b71607aa-b039-4662-b501-37c8c2c9d47e", All) \
    X(RevCym, "Reverse Cymbal", "76f05b9b-9d26-4c05-8f27-2aafd3a12f3c", All) \
    X(GuFrNo, "Guitar Fret Noise", "2803864c-e559-4e9a-94c5-74949c15319f", All) \
    X(BreNoi, "Breath Noise", "6667aafd-5fec-427d-bf3e-b951c759125c", All) \
    X(Seasho, "Seashore", "cd264ed7-e508-4a18-adcb-74c7f5f03951", All) \
    X(BirTwe, "Bird Tweet", "8ab42a17-fe7e-4f54-8724-82b741d0bb14", All) \
    X(TelRin, "Telephone Ring", "475072ec-bdb7-44a6-a65e-85b125ce187b", All) \
    X(Helico, "Helicopter", "f7c9329d-6418-4bf2-ad75-097aa1345347", All) \
    X(Applau, "Applause", "c3d3f12d-6b5c-4d68-b0aa-08a4a33feb6a", All) \
    X(Gunsho, "Gunshot", "09aeb594-11ee-4bcb-9cb4-47f0abf3f72f", All) \
    /* GM2 */ \
    X(AcGrPW, "Acoustic Grand Piano (wide)", "d38ac8f1-1051-4910-ae9e-91673e0ba61e", Gm2) \
    X(AcGrPD, "Acoustic Grand Piano (dark)", "02bb6571-0238-473a-9886-21dde13688c3", Gm2) \
    X(BrAcPW, "Bright Acoustic Piano (wide)", "8776f154-8812-4bb6-b4f3-b57a68b84b9f", Gm2) \
    X(ElGrPW, "Electric Grand Piano (wide)", "f582c869-8433-45bb-83cd-6e3a5d2ef1ad", Gm2) \
    X(HoToPW, "Honky-tonk Piano (wide)", "84f27d51-fc43-448a-8e90-a039205bce11", Gm2) \
    X(DeElP1, "Detuned Electric Piano 1", "e34d4201-f3c2-4920-b5dd-e438e0161573", Gm2) \
    X(ElP1VM, "Electric Piano 1 (velocity mix)", "03e8efbd-d5c1-4cc4-bc60-39b848dfa026", Gm2) \
    X(ElPi60, "60's Electric Piano", "992b1642-3aaa-4e6e-98a1-900a916a008d", Gm2) \
    X(DeElPi, "Detuned Electric Piano", "208228d0-9cd4-4eed-8b69-178cccf98c45", Gm2) \
    X(ElP2VM, "Electric Piano 2 (velocity mix)", "81b9e9da-5eaf-4cf3-acc1-898da3e3b66a", Gm2) \
    X(EPLege, "EP Legend", "b0ff3f72-174e-46d3-ad1c-6813effd9ede", Gm2) \
    X(EPPhas, "EP Phase", "b74c5226-f653-43be-ac80-e2714c288f2c", Gm2) \
    X(HaOcMi, "Harpsichord (octave mix)", "bfc746f0-7dc9-4cda-a817-d84fa1404980", Gm2) \
    X(HarWid, "Harpsichord (wide)", "e2c0661d-43dd-4544-93fa-66364c51b569", Gm2) \
    X(HaWiKO, "Harpsichord (with key off)", "16205522-7a8b-4c19-9ec8-302cf4536866", Gm2) \
    X(PulClv, "Pulse Clavinet", "65ca29cd-2757-4489-abef-86d9c80ce0ef", Gm2) \
    X(VibWid, "Vibraphone (wide)", "4767c642-770d-46ed-8b55-32bf1ab11e86", Gm2) \
    X(MarWid, "Marimba (wide)", "4a4ef04c-f188-4f09-bb35-1ef36e30830b", Gm2) \
    X(ChurBl, "Church Bell", "9eaa1993-bf0e-41b1-8f44-3513a1dbfebe", Gm2) \
    X(Carill, "Carillon", "293d4e6c-d16c-4e2f-932b-2bf38e75abbd", Gm2) \
    X(DeDrOr, "Detuned Drawbar Organ", "e57d4c61-d803-4bb0-a59e-8ac4e181aa11", Gm2) \
    X(It60Or, "Italian 60's Organ", "82803eb7-1663-4ed4-b58c-c693111d9fb5", Gm2) \
    X(DraOr2, "Drawbar Organ 2", "644790c3-ef7b-425a-94e1-52fee65c3866", Gm2) \
    X(DePrOr, "Detuned Percussive Organ", "9f13ad12-427b-4e7a-a306-b7bd7e179cdd", Gm2) \
    X(PerOr2, "Percussive Organ 2", "a0bf8577-8091-4c19-9c7a-3294da17935f", Gm2) \
    X(ChOrOM, "Church Organ (octave mix)", "7366f273-763d-4cf5-9681-db1374233f2e", Gm2) \
    X(DeChOr, "Detuned Church Organ", "bfd986c0-4886-4218-a06e-fde47b2f3394", Gm2) \
    X(PufOrg, "Puff Organ", "6bd80458-c558-428d-ae5d-d04cf39cce9a", Gm2) \
    X(Accor2, "Accordion 2", "07ad95fe-6de6-4d56-be4b-93a9fdbb8a11", Gm2) \
    X(Ukulel, "Ukulele", "116a88d0-8630-4866-b83b-02925a715dd5", Gm2) \
    X(AcGNKO, "Acoustic Guitar (nylon + key off)", "68de7bda-0b1f-4ac8-9ace-df836e2f4a7a", Gm2) \
    X(AcGuN2, "Acoustic Guitar (nylon 2)", "caf0942f-f03c-4e6d-9049-07b92f92c7ad", Gm2) \
    X(StGu12, "12-Strings Guitar", "0e541e79-a537-4b39-8334-bc0cabd64bf1", Gm2) \
    X(Mandol, "Mandolin", "9b82e03e-7b52-432b-96e5-a9e6bc64ab24", Gm2) \
    X(StGBod, "Steel Guitar with Body Sound", "2fb8ddf1-1576-4e27-9861-42d770a421b1", Gm2) \
    X(ElGuPS, "Electric Guitar (pedal steel)", "e03060c8-4cb4-4753-b5a1-77109b51c5db", Gm2) \
    X(ElGuDC, "Electric Guitar (detuned clean)", "34ebb744-c501-41f2-a67d-72925f04f5c5", Gm2) \
    X(MidTGu, "Mid Tone Guitar", "d710e515-afe8-4de8-ab5d-18b35ac37409", Gm2) \
    X(ElGuFC, "Electric Guitar (funky cutting)", "fa5da85a-6614-48be-a794-34f92ed4f6ef", Gm2) \
    X(ElGMVS, "Electric Guitar (muted velo-sw)", "2daa11b0-7ed4-4bd6-9691-e39a49cafa3a", Gm2) \
    X(JazMan, "Jazz Man", "a981aaad-4388-4200-8601-dd347fe7264c", Gm2) \
    X(GuiPin, "Guitar Pinch", "ec8c16c5-cccb-4489-8583-72cd1da3958f", Gm2) \
    X(DiGuWF, "Distortion Guitar (with feedback)", "eed018eb-dbb1-4d67-bfa7-89e3fcad490a", Gm2) \
    X(DisRGu, "Distorted Rhythm Guitar", "8805547b-bb55-441a-9b2e-bdf54b5c64b4", Gm2) \
    X(GuiFee, "Guitar Feedback", "f5242707-f703-4f59-8890-f8d6062b4aec", Gm2) \
    X(FinSlB, "Finger Slap Bass", "7d19e160-4657-4fd2-a7fb-ec92717a622d", Gm2) \
    X(SyBaWa, "Synth Bass (warm)", "b670c614-762b-49cc-8b54-0f4f3c2875bc", Gm2) \
    X(SyBa3R, "Synth Bass 3 (resonance)", "f9338162-a7ee-4680-84af-c93d230f7a04", Gm2) \
    X(ClvBas, "Clavi Bass", "b3e88f8e-586f-40cf-94ec-719e46a41794", Gm2) \
    X(Hammer, "Hammer", "a5b21488-a2a3-469f-9eeb-10c5473bd0ea", Gm2) \
    X(SyBa4A, "Synth Bass 4 (attack)", "ee2a65d9-4866-4250-ad44-0ca5958aa1a2", Gm2) \
    X(SyBaRu, "Synth Bass (rubber)", "d14fe0d5-8764-441c-bb72-067c5f81b91f", Gm2) \
    X(AttPul, "Attack Pulse", "588fc14a-b65d-4ca9-bde8-cd0365c64af1", Gm2) \
    X(ViSlAt, "Violin (slow attack)", "cf9c3c56-6ab7-44e1-8a5e-6ded78b5bcd5", Gm2) \
    X(YanChn, "Yang Chin", "caf87049-2ee1-4011-a4b0-420d6b7fcd00", Gm2) \
    X(StAnBr, "Strings and Brass", "44ed270d-2f2e-4c7c-b878-9f70d2c5e22e", Gm2) \
    X(St60s, "60s Strings", "906e1d09-b96d-460d-9310-c77d9793ca2e", Gm2) \
    X(SynSt3, "Synth Strings 3", "3dd6248a-8a08-41e1-ab66-1111fdbbd33b", Gm2) \
    X(ChAah2, "Choir Aahs 2", "b0170cfd-d941-4418-9a91-7f7a5bed5d84", Gm2) \
    X(Hummin, "Humming", "48ea5766-f3a7-46db-9dcb-2bcea6d42a52", Gm2) \
    X(AnaVoi, "Analog Voice", "9966fcc5-87e8-4b18-8a13-7e0186b11d5a", Gm2) \
    X(BasHtP, "Bass Hit Plus", "ce137c12-713e-4014-8b6f-5dba7464a83c", Gm2) \
    X(Hit6th, "6th Hit", "f93a59ad-174f-47d8-9005-bb9b233e2277", Gm2) \
    X(EurHit, "Euro Hit", "55bae73d-c4e8-4a23-af73-026e0fcd8f31", Gm2) \
    X(DkTrSf, "Dark Trumpet Soft", "5868b2d4-f5d5-4c2d-8e21-325b20c4b5cb", Gm2) \
    X(Tromb2, "Trombone 2", "36fd78c0-5b4d-44d9-8855-0334f6c076d9", Gm2) \
    X(BrTrbn, "Bright Trombone", "71f59075-4d8e-4c5d-9ec2-53de9fe94b24", Gm2) \
    X(MutTr2, "Muted Trumpet 2", "76283a0a-7451-4ce1-9ef5-f02d7d575c8e", Gm2) \
    X(FrHo2W, "French Horn 2 (warm)", "61afaef3-5bdf-4f9c-9be9-4e67f6441d19", Gm2) \
    X(BrS2OM, "Brass Section 2 (octave mix)", "863d8d7e-1d8f-4414-bb34-8ed4cfcb2020", Gm2) \
    X(SynBr3, "Synth Brass 3", "268e05b7-a3ca-4800-b3c0-071e8af0b3f1", Gm2) \
    X(AnSyB1, "Analog Synth Brass 1", "b706db22-ccae-49a1-9579-4fcb6ef571ce", Gm2) \
    X(JumBrs, "Jump Brass", "0ccbe22e-ad00-4533-b1f2-61c5a5bf6a5d", Gm2) \
    X(SynBr4, "Synth Brass 4", "bdbbf2ea-d181-44af-b257-53cd8353190d", Gm2) \
    X(AnSyB2, "Analog Synth Brass 2", "fb53ca34-fabf-4f5c-884d-259ba5bbd4dd", Gm2) \
    X(Le1AS2, "Lead 1a (square 2)", "40c3ea98-27b5-4203-b499-fbadbbbdcd8f", Gm2) \
    X(Le1BSi, "Lead 1b (sine)", "66fa7f5d-8fd9-4027-835a-508645ba9221", Gm2) \
    X(Le2AS2, "Lead 2a (sawtooth 2)", "8de346cc-1e85-411c-8272-69f008df3718", Gm2) \
    X(Le2BSP, "Lead 2b (saw + pulse)", "00c20006-fe03-4ed9-a1b5-2e03155b6424", Gm2) \
    X(Le2CDS, "Lead 2c (double sawtooth)", "98d3be73-6bcd-4938-8b9a-d24c852e8c11", Gm2) \
    X(Le2DSA, "Lead 2d (sequenced analog)", "6d8fbea5-8408-45f4-b29e-a7af391265de", Gm2) \
    X(Le5AWL, "Lead 5a (wire lead)", "ba434822-2ae2-46f7-9750-b68c6f259de3", Gm2) \
    X(Le8ASW, "Lead 8a (soft wrl)", "6a5c7a1b-89d0-46f0-84c1-eb5746abc202", Gm2) \
    X(Pa2ASP, "Pad 2a (sine pad)", "f29498f5-700f-46d7-8c99-68801856bfdc", Gm2) \
    X(Pa4AIt, "Pad 4a (itopia)", "4cc2a37f-65f5-4175-881c-4ee1b16fefa2", Gm2) \
    X(FX3ASM, "FX 3a (synth mallet)", "bf1e71c2-6ea6-4533-b3f2-bdbe6a82b5f6", Gm2) \
    X(FX7AEB, "FX 7a (echo bell)", "92eb6348-b120-4e15-b448-78f0ef64776a", Gm2) \
    X(FX7BEP, "FX 7b (echo pan)", "b46203ad-d72f-4bb1-85af-a98207d7590a", Gm2) \
    X(Sit2Be, "Sitar 2 (bend)", "cb21cb10-07d6-4d5d-b26d-3c028e0e0e01", Gm2) \
    X(TaiKot, "Taisho Koto", "26749ecb-8890-4bd4-8b8d-2ef11bca88cb", Gm2) \
    X(Castan, "Castanets", "0c70c095-9d8a-417f-9d07-518a88e8f96b", Gm2) \
    X(ConBD, "Concert Bass Drum", "f7724fba-25e1-4ae2-a4a6-4e643456343b", Gm2) \
    X(MeTo2P, "Melodic Tom 2 (power)", "cb205d14-f49b-4e6c-a541-15601e054e8b", Gm2) \
    X(RhBoTo, "Rhythm Box Tom", "3f8fc41d-09e7-4741-9a6f-0cf4a750e856", Gm2) \
    X(EleDru, "Electric Drum", "338b8d65-e671-4f48-b93f-5e34a452550a", Gm2) \
    X(GuCuNo, "Guitar Cutting Noise", "6d693343-b370-4868-870f-10f22ff792fa", Gm2) \
    X(AcBaSS, "Acoustic Bass String Slap", "d21cbf48-e0ed-4a8d-b091-f31408d09388", Gm2) \
    X(FlKyCl, "Flute Key Click", "6c9acb3d-233a-4ad7-8945-3ba9ba484eb3", Gm2) \
    X(Rain, "Rain", "a232ce2e-c89c-4206-b406-08f8ada11500", Gm2) \
    X(Thunde, "Thunder", "92d2f72f-3cf6-47ac-84f2-4afa8305b1c7", Gm2) \
    X(Wind, "Wind", "26d77bc4-21b2-452d-bc62-bf76cfe0784c", Gm2) \
    X(Stream, "Stream", "8cffd732-f666-4c92-9ba8-a53a00bf5b04", Gm2) \
    X(Bubble, "Bubble", "1ecf0046-aa98-448a-868c-f897360094ea", Gm2) \
    X(Dog, "Dog", "a29fcacf-5df0-48fd-8864-baa63224e2b6", Gm2) \
    X(HorGal, "Horse Gallop", "9a5b25a2-740a-403d-b5f2-c68972acbae5", Gm2) \
    X(BirTw2, "Bird Tweet 2", "34010e37-c33f-4afa-8473-e7df04031601", Gm2) \
    X(TelRi2, "Telephone Ring 2", "f019324d-05c6-4d88-a804-f2737b6f57c4", Gm2) \
    X(DoorCr, "Door Creaking", "845d9edf-e595-4ed6-b315-408361d42712", Gm2) \
    X(Door, "Door", "dab1da6e-2219-4df0-aef1-18f8c61ceb4f", Gm2) \
    X(Scratc, "Scratch", "83b72964-952d-4f47-ae0c-b7f18e01e4e2", Gm2) \
    X(WinChm, "Wind Chime", "e2630d5b-1b85-45fa-8827-2a4b1a1f1a2e", Gm2) \
    X(CarEng, "Car Engine", "f2a181cb-bb50-40e1-a0f3-5d491c306ee2", Gm2) \
    X(CarSto, "Car Stop", "ee99cbd4-e957-451b-8791-80d04c07b280", Gm2) \
    X(CarPas, "Car Pass", "d96c3e1c-27dc-4a29-abf0-fbea1327968f", Gm2) \
    X(CarCrs, "Car Crash", "f7602dbc-9512-4290-8391-831ee5abceb4", Gm2) \
    X(Siren, "Siren", "bd171a8d-58b4-486d-bfab-2d26f972de50", Gm2) \
    X(Train, "Train", "10aaa622-c780-4e9f-8bb8-e585f0a2e42f", Gm2) \
    X(Jetpla, "Jetplane", "a682bb64-c77e-4a60-919a-4edea2473fa9", Gm2) \
    X(Starsh, "Starship", "3e4412a9-3d40-4b8f-88b3-c46b401c70d3", Gm2) \
    X(BurNoi, "Burst Noise", "c21fbc20-f240-4d39-8732-909d96ef6d9f", Gm2) \
    X(Laughn, "Laughing", "fc1d6a5f-f015-4de7-86e5-39f1f7388e37", Gm2) \
    X(Scrmng, "Screaming", "18d939a6-cc44-49f4-be82-435acc5a4d26", Gm2) \
    X(Punch, "Punch", "06c4c0db-d1e2-4ecd-a17a-25f6415cab15", Gm2) \
    X(HrtBet, "Heart Beat", "72a7d0c2-0e45-4f39-9d9a-5aaded0b8464", Gm2) \
    X(Footst, "Footsteps", "82b1856f-10c3-427c-b327-72ab3bd01ced", Gm2) \
    X(MchGun, "Machine Gun", "6053a166-2fe3-4ee2-8440-8ffcfaa0496d", Gm2) \
    X(Laser, "Lasergun", "1e54f76a-1c52-4f30-9a6a-8db93e3b81d2", Gm2) \
    X(Explos, "Explosion", "5de74f3b-65d0-46d5-89ea-df13804ec56c", Gm2) \
    /* GS */ \
    X(UprPia, "Upright Piano", "6f45b2db-be1f-47c1-b46d-8fed0e076494", Gs) \
    X(MilPia, "Mild Piano", "b105b734-e841-4bb3-abec-1880c6f9f565", Gs) \
    X(UpPiWi, "Upright Piano Wide", "bc23a253-e149-47b3-be43-ed51436c130d", Gs) \
    X(MiPiWi, "Mild Piano Wide", "2c829765-ffed-4f93-b7cd-1e760c1b515c", Gs) \
    X(EurPia, "European Pianoforte", "efa9ef17-d57a-4bc5-926f-9ae7f5d8165e", Gs) \
    X(PiaStr, "Piano + Strings", "2e36fb74-0be9-462c-9f12-121475fdc5f7", Gs) \
    X(PiaSt2, "Piano + Strings 2", "08f906b5-7186-40ac-a3e1-087627dbed3a", Gs) \
    X(PiaCh1, "Piano + Choir 1", "b353ff65-b8bf-4e23-be7a-6751572f2ae5", Gs) \
    X(PiaCh2, "Piano + Choir 2", "dbc81dd4-30af-4030-aaf6-2be1c02577a1", Gs) \
    X(PopPia, "Pop Piano", "f8562d42-e861-4b33-ab7d-5e58a2f283a2", Gs) \
    X(RocPia, "Rock Piano", "7156b7c6-0770-42e3-a76e-285877a41629", Gs) \
    X(PoPiWi, "Pop Piano Wide", "5dc285ef-a099-408b-bf47-7fa279e29286", Gs) \
    X(RoPiWi, "Rock Piano Wide", "9c0c0401-3c3b-4688-bfb1-e6124be0cc1a", Gs) \
    X(DanPia, "Dance Piano", "e7b67250-f683-479d-9456-41b1b58de02f", Gs) \
    X(ElGPR1, "Electric Grand Piano + Rhodes 1", "64c08778-6bbb-4ea4-be6d-52c6ae5a3f23", Gs) \
    X(ElGPR2, "Electric Grand Piano + Rhodes 2", "c882679b-89bc-4664-bcad-5a8c5349e4cf", Gs) \
    X(Pia3Wi, "Piano 3 Wide", "2488911c-acfd-49cc-ae93-e48170223e21", Gs) \
    X(HonTo2, "Honky-tonk 2", "cfd20d71-ef7e-4910-be54-ea833c9a9e32", Gs) \
    X(SySoEP, "Synth Soft Electric Piano", "981d5ba6-79b1-4263-b20c-597bc21f720c", Gs) \
    X(ChElPi, "Chorus Electric Piano", "946d5299-a47f-4f50-bb31-cbc720dff181", Gs) \
    X(SiRhPi, "Silent Rhodes Piano", "2dc6a978-e72a-44ac-922d-4e5b3740274e", Gs) \
    X(FMSAEP, "FM + SA Electric Piano", "dcd5bb97-9ffc-44db-ab2a-fa888d38941c", Gs) \
    X(DiElPi, "Distortion Electric Piano", "0f8780b1-cc80-4fcd-b6c0-5ced6206c436", Gs) \
    X(Wurly, "Wurly", "6637935a-7c9f-40b2-943a-7547002d0aa7", Gs) \
    X(HaRhPi, "Hard Rhodes Piano", "d641ae4d-e2b9-49ef-810e-8ec65366c326", Gs) \
    X(MeRhPi, "Mellow Rhodes Piano", "8c6a862a-f04f-43a9-9077-2a2b2b5fdb6d", Gs) \
    X(ElePi3, "Electric Piano 3", "1046c319-0c29-435c-b644-1d2133ebaf07", Gs) \
    X(DeElP2, "Detuned Electric Piano 2", "80bfcca6-bdf8-4501-8937-c6b7f9ee0acd", Gs) \
    X(DeElP3, "Detuned Electric Piano 3", "2da24ebf-79c7-4bcb-be31-5de7d93beb1a", Gs) \
    X(ElPiLe, "Electric Piano Legend", "d5118355-64af-45b2-8fe0-49b20f66635d", Gs) \
    X(SyFMEP, "Synth FM Electric Piano", "303d0faf-48bf-4b5e-bff0-1a506279cf73", Gs) \
    X(HaFMEP, "Hard FM Electric Piano", "2fe3a76e-f9f2-48a4-8a55-fa10eed6fd01", Gs) \
    X(ElPiPh, "Electric Piano Phase", "deabd9b1-806e-4afd-b4fc-000c9d6c0e57", Gs) \
    X(Harps2, "Harpsichord 2", "df64c1d8-cc02-4615-8898-30839013267f", Gs) \
    X(Harps3, "Harpsichord 3", "3b8d73b7-00b9-4665-83f0-1f35285cf590", Gs) \
    X(CouHar, "Coupled Harpsichord", "1678e35c-020b-4fd2-935f-72849a083874", Gs) \
    X(HarpWi, "Harpsichord Wide", "5c2ffb61-2231-47dc-84ac-517986b51fd8", Gs) \
    X(HarOve, "Harpsichord Overdriven", "e199838a-5f43-4e23-b3cd-44dd2806fcd1", Gs) \
    X(SynHps, "Synth Harpsichord", "c0e8fa8b-ba3e-49bd-b38e-6ba60439d1d1", Gs) \
    X(Clavi2, "Clavinet 2", "549eac2c-31bd-4d2d-b20f-517e79b8a09c", Gs) \
    X(AttCl1, "Attack Clavinet 1", "58371701-fd8b-48d6-8d7b-561bed1e5259", Gs) \
    X(AttCl2, "Attack Clavinet 2", "64a3ddf8-f8f3-4957-b1e6-67d1666a8a25", Gs) \
    X(ComCla, "Comp Clavinet", "8b0c8715-41b3-424f-926d-64c7728d31f0", Gs) \
    X(ResCla, "Resonant Clavinet", "bd683d46-55e8-4b79-88d4-96a2c6d459b1", Gs) \
    X(PhaCla, "Phase Clavinet", "f0f7ab66-e4af-4150-b683-419975f7642f", Gs) \
    X(ClaOve, "Clavinet Overdriven", "d4f95f10-769a-496b-a1da-6053544b79be", Gs) \
    X(AnaCla, "Analog Clavinet", "adb2ad70-cc43-444e-abd3-edaf70838b5b", Gs) \
    X(JP8Cl1, "JP8 Clavinet 1", "d865f75c-ac27-4bea-be6c-0d4ab0cb0c62", Gs) \
    X(JP8Cl2, "JP8 Clavinet 2", "d8df5f78-e83b-4247-b664-b329fa9d4a36", Gs) \
    X(SyRiCl, "Synth Ring Clavinet", "10ef7a57-e115-4f63-8680-eb3fc7fb6808", Gs) \
    X(SyDiCl, "Synth Distortion Clavinet", "8c216ffb-cffd-449e-a197-11e7505c43f5", Gs) \
    X(J8000C, "JP8000 Clavinet", "d1da1754-cc5c-40c1-9e6b-912471c906e2", Gs) \
    A(PulClv, "Pulse Clavinet", Gs) \
    X(PopCel, "Pop Celesta", "7a78598a-466f-4781-8350-2cca9fe2222f", Gs) \
    X(MusBo2, "Music Box 2", "08936d97-6577-4d93-bf93-d4772a12e47c", Gs) \
    X(SyMuBo, "Synth Music Box", "109dbc0f-06f5-43df-bc2a-17021f93e31a", Gs) \
    X(PopVib, "Pop Vibraphone", "6983dc98-9c5f-48d1-8e1f-d356b1cf3b1d", Gs) \
    X(VibrWi, "Vibraphone Wide", "5951eeac-061c-43a1-8dd5-5c762a56b35f", Gs) \
    X(Vbrphn, "Vibraphones", "cd3cf569-40ce-463c-ba52-5cdc51bae24c", Gs) \
    X(MariWi, "Marimba Wide", "7b823aca-2742-42e0-8e44-604ac7f743f3", Gs) \
    X(Barafo, "Barafon", "521c5326-9fe5-4d06-b3a9-13f59d768d45", Gs) \
    X(Baraf2, "Barafon 2", "d3168703-6d92-4512-8289-5906275cf9e5", Gs) \
    X(LogDru, "Log drum", "82b5d239-7252-4167-9487-1762f09cfa16", Gs) \
    X(XylWid, "Xylophone Wide", "52a1b6b2-6c4e-485c-8a93-53c296325956", Gs) \
    A(ChurBl, "Church Bell", Gs) \
    A(Carill, "Carillon", Gs) \
    X(ChuBe2, "Church Bell 2", "e210af2c-49cf-45ff-ae29-e28bbd18797c", Gs) \
    X(TuBeWi, "Tubular Bell Wide", "1f9e354a-c374-40b0-a445-74eeb6e839f1", Gs) \
    X(Santu2, "Santur 2", "8f691ea3-9682-4562-af81-038ccc33e110", Gs) \
    X(Santu3, "Santur 3", "30b73479-d2ad-4e12-a250-6547ac3be38e", Gs) \
    X(Cimbal, "Cimbalom", "8034d2f4-6e78-4a9c-9736-7dc9b43af980", Gs) \
    X(Zithe1, "Zither 1", "c40e76d4-dbaa-40c1-b565-370e0685d7d7", Gs) \
    X(Zithe2, "Zither 2", "da33d1fc-0a39-4c0c-baef-ccf0a177bd94", Gs) \
    X(Dulcme, "Dulcimer", "230cb6bb-6155-459c-bc9f-190a0dc8a33d", Gs) \
    X(Org101, "Organ 101", "fad5efbc-f05c-4476-9cfb-b230d52cd050", Gs) \
    X(FulOr1, "Full Organ 1", "aad863f3-a82e-4098-8021-4e87f8a8a15c", Gs) \
    X(FulOr2, "Full Organ 2", "c09196b8-366e-4f19-a4fe-cb3bc9be4d61", Gs) \
    X(FulOr3, "Full Organ 3", "f88f4718-0da2-4ef7-8f4e-0939c1a82582", Gs) \
    X(FulOr4, "Full Organ 4", "8d062d07-adb4-4bd4-812a-5f2a2e4a0b53", Gs) \
    X(FulOr5, "Full Organ 5", "059534c5-ff80-4a06-8f89-48500659a3d9", Gs) \
    X(FulOr6, "Full Organ 6", "d6378198-039c-47b3-bf9c-f9fdcd42af85", Gs) \
    X(TreOrg, "Tremolo Organ", "059bd6ec-bd36-4464-9083-005144347a86", Gs) \
    X(OrgOve, "Organ Overdriven", "e127384a-ea19-42cd-8a0f-2c8b5a0a266b", Gs) \
    X(FulOr7, "Full Organ 7", "78422480-baef-4c83-bc25-59df98f283fc", Gs) \
    X(FulOr8, "Full Organ 8", "1adc84c3-1029-4bf0-aa4e-e0f97aa23b4f", Gs) \
    X(FulOr9, "Full Organ 9", "098c19cc-7366-411d-aa1c-51b2c9cb7673", Gs) \
    X(Org601, "60's Organ 1", "f83d7dbe-b7c1-4a02-920d-d357398f6b48", Gs) \
    X(Org602, "60's Organ 2", "f97bdd2d-10ff-45dd-a718-f572b1e31fce", Gs) \
    X(Org603, "60's Organ 3", "506349ae-b1ae-4127-be53-e31e0018f251", Gs) \
    X(FarOrg, "Farf Organ", "8cce55cc-ae02-4133-8c76-aaadb52fea46", Gs) \
    X(CheOrg, "Cheese Organ", "9c2471ff-58eb-441b-81ea-415585a4f372", Gs) \
    X(D50Org, "D-50 Organ", "b89d9935-85dc-4e26-b980-f0016ccad5e4", Gs) \
    X(JunOrg, "JUNO Organ", "74e50eee-a217-45a4-b78a-3eeb460d844c", Gs) \
    X(HybOrg, "Hybrid Organ", "49cb9ff0-0360-426b-9090-dfbb4041db7a", Gs) \
    X(VSOrga, "VS Organ", "e47690ca-d852-4210-81b7-737d2451fb8f", Gs) \
    X(DiChOr, "Digital Church Organ", "9e00a03e-1655-488b-9d37-b47c1c0e8e1a", Gs) \
    X(JX8POr, "JX-8P Organ", "8e4bef6c-8ed2-499c-ae46-bde4ad065d3e", Gs) \
    X(FMOrg, "FM Organ", "d8d57419-03fd-4f44-a557-6f810acab074", Gs) \
    X(ElOr70, "70's Electric Organ", "e7ce038b-e563-4461-aff1-7bac33276897", Gs) \
    X(EvBaOr, "Even Bar Organ", "7277073f-a7d7-454c-b30b-fa9c96893ac8", Gs) \
    X(OrgBas, "Organ Bass", "7e0b8013-5d3f-40f3-b67c-c03ab9fb4504", Gs) \
    X(Org5th, "5th Organ", "3bb4352d-f8e6-4a9b-a099-16d58b1453b3", Gs) \
    X(JazOrg, "Jazz Organ", "3ebcf666-95a4-4c16-8ef0-5c2dd0e67286", Gs) \
    X(ElO162, "Electric Organ 16+2", "8c4be5dc-09b7-4f58-a9a2-ceb19fbcfa22", Gs) \
    X(JazOr2, "Jazz Organ 2", "2588a6c1-7271-429b-bb30-4f8281e7fec1", Gs) \
    X(JazOr3, "Jazz Organ 3", "bdd3b5f8-9bff-4ac8-98a7-625e8be7ef0b", Gs) \
    X(JazOr4, "Jazz Organ 4", "f4fdd15e-445b-455b-918f-accd0ed33247", Gs) \
    X(JazOr5, "Jazz Organ 5", "eeff757d-5be6-4881-b61f-096f392dc0fc", Gs) \
    X(JazOr6, "Jazz Organ 6", "2123858d-c3c3-421b-8743-0c52f04d4b72", Gs) \
    X(ChoOr2, "Chorus Organ 2", "54616798-3174-455f-a4fc-86e619cf209f", Gs) \
    X(OctOrg, "Octave Organ", "530b1c36-1e8d-4d94-ad4c-bb194428cf8c", Gs) \
    X(PercOr, "Percussive Organ", "8cc3fae1-874e-46d0-8957-13d44f9177d2", Gs) \
    A(PerOr2, "Percussive Organ 2", Gs) \
    X(PerOr3, "Percussive Organ 3", "c5f9eb56-71e4-48aa-b22d-ab6b63aa65a2", Gs) \
    X(PerOr4, "Percussive Organ 4", "1beb0a62-3626-4407-aa35-dd2b16815d1a", Gs) \
    X(RotOr1, "Rotary Organ 1", "659b014b-ffa7-4129-8ae8-9c8da1366ae2", Gs) \
    X(RoOrSl, "Rotary Organ Slow", "e55be1a4-378d-459f-8bd4-255def351f02", Gs) \
    X(RocOr1, "Rock Organ 1", "1906a6a3-d096-49a1-af3a-338ddec1f854", Gs) \
    X(RocOr2, "Rock Organ 2", "2e0032bf-30c1-4e88-aedd-93eb9046c7ef", Gs) \
    X(RoOrFa, "Rotary Organ Fast", "60cc58a9-3cdf-4a91-8d83-15477a9a2c93", Gs) \
    X(ChuOr2, "Church Organ 2", "5f9eb26a-3caf-48d6-8646-b107410b4a0e", Gs) \
    X(ChuOr3, "Church Organ 3", "90648637-d0a8-49ff-9aae-d6997347f55d", Gs) \
    X(OrgFlu, "Organ Flute", "ca228007-dce8-47e6-a37c-b24faf6f55c9", Gs) \
    X(TreFlu, "Tremolo Flute", "749203d0-f409-48e3-a2bd-7fd743ffc255", Gs) \
    X(TheOrg, "Theater Organ", "f2ac23f6-2ede-44b1-9b42-8dd0b32092c1", Gs) \
    X(WinOrg, "Wind Organ", "73902f39-4f0d-4a21-ba6b-79fa8814f19c", Gs) \
    A(PufOrg, "Puff Organ", Gs) \
    X(AccIta, "Accordion Italian", "c569ff72-8860-4c3b-b13d-bfa0675de012", Gs) \
    X(DisAcc, "Distortion Accordion", "e2c631bb-ba2d-4d5f-977e-5d2d28fc2453", Gs) \
    X(ChoAcc, "Chorus Accordion", "855bed7a-cdfc-4d86-97e3-9fcb66c43b20", Gs) \
    X(HarAcc, "Hard Accordion", "d13afd65-bd39-48af-9f60-9cc5f9364683", Gs) \
    X(SofAcc, "Soft Accordion", "2ae9f612-5d11-4faa-abc6-808145a2f980", Gs) \
    X(Harmn2, "Harmonica 2", "c734fb5b-7dc8-4980-9fb1-4a7cbe26c958", Gs) \
    X(BHrpBa, "B. Harp Basic", "a3932799-07b9-4eac-b2fd-74030cf0ad0d", Gs) \
    X(BHrpSu, "B. Harp Suppl", "bd163290-675f-4864-b9b4-e010666c8257", Gs) \
    X(Bando2, "Bandoneon 2", "10d4afc9-fc27-41ff-b484-2d372ca79ee5", Gs) \
    X(Bando3, "Bandoneon 3", "fb51a60f-d9b1-4148-a2ed-d18fe5573a78", Gs) \
    A(Ukulel, "Ukulele", Gs) \
    X(NyStGO, "Nylon String Guitar Overdriven", "2272f710-a4a8-4ad4-ae76-c705d0499cc6", Gs) \
    X(VelHar, "Velo Harmonics", "01934b2e-acdd-4c10-acf4-d99f228746d9", Gs) \
    X(NyStG2, "Nylon String Guitar 2", "29622f0c-143e-4ad4-b82f-d3ba8bf0b6ab", Gs) \
    X(LeqGui, "Lequint Guitar", "788562f7-ea62-4ce6-ab0c-95093b493222", Gs) \
    X(StrG12, "12-String Guitar", "aad8c80c-eb1b-414a-9d6e-42a17e4b35de", Gs) \
    X(NyStSG, "Nylon + Steel String Guitar", "5ce2141f-3372-4d88-9da2-eead3f5e5ef9", Gs) \
    X(AtStSG, "Attack Steel String Guitar", "f0dcd482-3ca1-45af-beac-2e4f2459df51", Gs) \
    A(Mandol, "Mandolin", Gs) \
    X(Mando2, "Mandolin 2", "49185506-5a0c-4b10-8ab0-747847af51e7", Gs) \
    X(ManTre, "Mandolin Tremolo", "12992dc6-667f-4233-9968-35fa592e1da0", Gs) \
    X(StStG2, "Steel String Guitar 2", "6258acc0-de46-466b-8097-02a12563e1b6", Gs) \
    X(StSGBS, "Steel String Guitar with Body Sound", "64d03a97-b894-4a87-b21e-a7da3efa4136", Gs) \
    X(MelGui, "Mellow Guitar", "05ed598d-d1bb-4fda-9697-12c593d43b28", Gs) \
    X(PedSGt, "Pedal Steel Guitar", "765fa3cc-6793-4ded-9381-2e631e5830d3", Gs) \
    X(ClHaGu, "Clean Half Guitar", "61103134-800c-4ead-9a75-6745229e2996", Gs) \
    X(OpHaG1, "Open Hard Guitar 1", "82945e62-8807-442d-b380-21a1ab1018c9", Gs) \
    X(OpHaG2, "Open Hard Guitar 2", "9c8f28bf-91e2-4881-a196-2cd32bcb54dc", Gs) \
    X(StClGu, "Stratocaster Clean Guitar", "812be66e-0073-4b0b-9e7c-356577700f3e", Gs) \
    X(AtClGu, "Attack Clean Guitar", "1ef3ebb3-86ed-4956-afb1-4498e43eee84", Gs) \
    X(ChoGui, "Chorus Guitar", "41241731-6c96-4e4d-b5f2-515a858beb44", Gs) \
    X(StChGu, "Stratocaster Chorus Guitar", "9e32509c-07d0-434d-a7c3-10c59dac67d6", Gs) \
    X(TeFrPi, "Telecaster Front Pick", "ff5a5809-2a31-48be-b334-96e890a81564", Gs) \
    X(TeRePi, "Telecaster Rear Pick", "768fd7a5-34e8-4d64-bf59-bb92bdac8eac", Gs) \
    X(TeClFf, "Telecaster Clean ff", "7d93a3eb-69d0-4553-ac5a-3e92cf0e3c17", Gs) \
    X(TelCl2, "Telecaster Clean 2:", "25658d81-117d-4aaa-bb28-e310db9cc075", Gs) \
    X(LePaRP, "Les Paul Rear Pick", "e3f78a9d-6c48-4644-a58a-9a1234901daf", Gs) \
    X(LePaR2, "Les Paul Rear 2", "87abd3e9-5c4c-4357-9258-eab2fd46da75", Gs) \
    X(LePaRA, "Les Paul Rear Attack", "b929aabe-8d72-4958-9f5e-901d5b7d57b5", Gs) \
    A(MidTGu, "Mid Tone Guitar", Gs) \
    X(ChuRua, "Chung Ruan", "29c5b9a3-9ba9-4b9d-9f05-9343b6174113", Gs) \
    X(ChuRu2, "Chung Ruan 2", "5dd212a4-9dbd-40e9-9756-c882617fee65", Gs) \
    X(MutDGu, "Muted Distortion Guitar", "d5867199-051f-4097-8ef6-92c146ba9ac0", Gs) \
    X(TeMuGu, "Telecaster Muted Guitar", "2d715568-2ea4-4a46-9851-41bcd5eb98d7", Gs) \
    X(FuPoGu, "Funk Pop Guitar", "7582bf6f-23fa-423f-89da-c2c986a960d2", Gs) \
    X(FunGu2, "Funk Guitar 2", "dc7ddbc0-1a62-49ab-bb89-e4d458e33c04", Gs) \
    A(JazMan, "Jazz Man", Gs) \
    X(OveGu2, "Overdrive Guitar 2", "6b03f025-7c07-456b-8267-016a53ef732c", Gs) \
    X(OveGu3, "Overdrive Guitar 3", "650aadf1-e5f7-4ba9-b4b7-b50dd17a3994", Gs) \
    X(MoDrGu, "More Drive Guitar", "0ac7f9de-cd6c-4002-8c33-bad4670548a7", Gs) \
    A(GuiPin, "Guitar Pinch", Gs) \
    X(AtDrGu, "Attack Drive Guitar", "c3eb61b7-a9ff-4b2c-8e68-a794ea9e1faa", Gs) \
    X(LPOvG1, "Les Paul Overdrive Guitar", "a00184d0-3733-4d9a-98d3-d5ee61bd094e", Gs) \
    X(LPOvG2, "Les Paul Overdrive Guitar:", "757948de-cb1a-4cba-be9b-44b2864b9b89", Gs) \
    X(LePaHD, "Les Paul Half Drive", "3bac96f8-2296-4e31-ab45-7ac5767137d8", Gs) \
    X(LePHD2, "Les Paul Half Drive 2", "020b9592-6519-46c1-86b9-3d5e972fd6a2", Gs) \
    X(LePaCh, "Les Paul Chorus", "14d1c2f4-e90c-4fb7-945b-31f110fbe502", Gs) \
    X(DisGu2, "Distortion Guitar 2", "26b9fa66-6617-4d6e-b78c-213e86d4ea49", Gs) \
    X(DazGui, "Dazed Guitar", "7bbc3c6d-7103-481b-99f1-9630347f9cd3", Gs) \
    X(DistGu, "Distortion Guitar:", "fe044b3b-9d23-44dd-b92e-1e076211ce77", Gs) \
    X(DiFaGu, "Distortion Fast Guitar", "545998de-0d70-4b9f-89a3-2035679f5b58", Gs) \
    X(AttDis, "Attack Dist", "26d217c4-18a8-4ae2-b5de-55c93751558d", Gs) \
    X(FedGui, "Feedback Guitar", "c9ec5e48-84d0-4e46-b172-6977907d76f8", Gs) \
    X(FedGu2, "Feedback Guitar 2", "5a7a5c79-ff0a-44e8-9218-2b0ca42b4ddc", Gs) \
    X(PowGui, "Power Guitar", "fe6b450a-f69f-485e-af2c-19057e8070ec", Gs) \
    X(PowGu2, "Power Guitar 2", "1701845d-f806-48d3-8781-39248800328e", Gs) \
    X(Dis5th, "5th Distortion", "3b27dfa0-2cf6-4d0b-93b2-e418de97619d", Gs) \
    X(RoRhGu, "Rock Rhythm Guitar", "b36c3bb9-1df5-4419-883f-2f8e6ab74231", Gs) \
    X(RocRG2, "Rock Rhythm Guitar 2", "df7ae2e5-6d36-4690-b724-958bee785d75", Gs) \
    X(DiRhGu, "Distortion Rhythm Guitar", "3df70db8-71ef-41bf-a649-a02c3c2f2e43", Gs) \
    A(GuiFee, "Guitar Feedback", Gs) \
    X(GuiFe2, "Guitar Feedback 2", "4a6e8c03-af33-420c-87fd-780fa704771f", Gs) \
    X(AcGuHa, "Acoustic Guitar Harmonics", "b7bffe27-8c83-49f6-9661-9d3889dfd568", Gs) \
    X(ElBaHa, "Electric Bass Harmonics", "611587e7-a0c2-4a3b-8a88-9f9a58c4d009", Gs) \
    X(RocBas, "Rockabilly Bass", "e3c13abc-203a-4b61-8ff9-d51ba1a5e784", Gs) \
    X(WiAcBa, "Wild Acoustic Bass", "8dfa9aca-c486-4ae5-80a4-5da7099b717d", Gs) \
    X(AtAcBa, "Attack Acoustic Bass", "1eb1a9cf-f24d-47cd-9f1a-69c2d9cef567", Gs) \
    X(BasOHH, "Bass + OHH", "ffa7cf65-ade0-466a-9b6a-5fd2e32d04bf", Gs) \
    X(FinBa2, "Fingered Bass 2", "96047196-6fa5-4f90-8428-a2aca58c027e", Gs) \
    X(JazBas, "Jazz Bass", "e07628c4-e4b4-40ac-8a5e-6e1adb17ea38", Gs) \
    X(JazBa2, "Jazz Bass 2", "ccd5f79c-b495-41f8-9983-f9bfaf355e21", Gs) \
    X(RockBa, "Rock Bass", "aa141b68-2fda-411c-95dc-05e942be7d61", Gs) \
    X(HeaBas, "Heart Bass", "b6ed2e19-a47b-425c-ad37-637715e12bc1", Gs) \
    X(AttFin, "Attack Finger", "1475c672-07a2-42fc-8786-dc6d1c75e945", Gs) \
    X(FinSla, "Finger Slap", "e52e4cea-3da5-42ff-a035-62b665f82a5e", Gs) \
    X(ChJaBa, "Chorus Jazz Bass", "1380e7e6-3dc7-42c6-855c-0106d71924d5", Gs) \
    X(FiBaHa, "Fingered Bass/Harmonics", "7e024ca2-20a2-44fb-9c6f-fd5a1ea0cf09", Gs) \
    X(PicBa2, "Picked Bass 2", "4ba52651-043c-4aa7-a7db-5c2f77b51730", Gs) \
    X(PicBa3, "Picked Bass 3", "f7ccce25-fbbc-4ff1-8366-90cbcc314c41", Gs) \
    X(PicBa4, "Picked Bass 4", "b4431630-ce17-4aa2-94b4-2c8b233ceb1e", Gs) \
    X(DouPic, "Double Pick", "304458fc-e81d-4b48-92b6-4eb4e3ccbe6f", Gs) \
    X(MutPiB, "Muted Pick Bass", "7090dfea-2cad-4f0f-bc93-f4bdefa05c65", Gs) \
    X(PiBaHa, "Picked Bass/Harmonics", "259115f0-75fe-49b6-87a4-13eb2e9ac0a2", Gs) \
    X(FreBa2, "Fretless Bass 2", "7e39a54c-1438-4aad-872b-180a73607cb6", Gs) \
    X(FreBa3, "Fretless Bass 3", "b9b41fb6-eafe-459c-9164-1d65a14b2dfe", Gs) \
    X(FreBa4, "Fretless Bass 4", "04ec0350-12ca-4c32-a650-17d6b80e0594", Gs) \
    X(SynFrB, "Synth Fretless Bass", "fc90ac4a-da2f-4de6-b9a5-cc3b81a5aaea", Gs) \
    X(MrSmoo, "Mr.Smooth", "c7d71821-7380-480d-ac65-a6ca99c6324f", Gs) \
    X(WoFrBa, "Wood+Fretless Bass", "201c0272-5174-4b78-a383-62a436ca43ed", Gs) \
    X(SlaPop, "Slap Pop", "abd57cf5-bbf9-4a0c-9d65-4eb4029c3c73", Gs) \
    X(ReSlBa, "Resonant Slap Bass", "e0de673a-5b21-4ff2-9fa0-fcae89df986d", Gs) \
    X(UniSla, "Unison Slap", "f3c3d1ec-766c-4fd5-bd80-5165de456dff", Gs) \
    X(SlaBa3, "Slap Bass 3", "a9b0578e-176e-4323-8bdc-7284e6b1bf43", Gs) \
    X(FMSlBa, "FM Slap Bass", "43ffbd29-fcc2-4442-bb52-30c852eaa817", Gs) \
    X(SyB101, "Synth Bass 101", "6a2cbf0b-4a6b-4848-9181-a7d836383885", Gs) \
    X(CSBass, "CS Bass", "6ce016db-f480-4f04-b215-6d90bafb587a", Gs) \
    X(JP4Bas, "JP-4 Bass", "2c54a423-3833-4e7c-bdce-a640af7862fe", Gs) \
    X(JP8Bas, "JP-8 Bass", "8ace10b3-e644-4a56-a544-b193f799538a", Gs) \
    X(P5Bass, "P5 Bass", "ae167efd-04f0-4768-97c8-a2affe8d2deb", Gs) \
    X(JpmBas, "JPMG Bass", "f6acf8a8-90de-4145-8ab8-0e5aeac89dcb", Gs) \
    X(AciBas, "Acid Bass", "09742817-f989-480a-87dd-ef253b67bcce", Gs) \
    X(TB303B, "TB303 Bass", "4fa224f5-7e36-4c2f-b22c-d1629a2d2fe1", Gs) \
    X(TekBas, "Tekno Bass", "2c96da72-2873-40bd-a57b-6e8722bfbd7c", Gs) \
    X(T303B2, "TB303 Bass 2", "38aa4967-0f78-430b-8e41-0522caafe3b3", Gs) \
    X(KiT303, "Kicked TB303", "c3aa9a91-a3eb-44ca-9cdd-30a4ddf11c5e", Gs) \
    X(T303SB, "TB303 Saw Bass", "3597e669-5677-4663-9b84-c5d7455ee8b5", Gs) \
    X(Ru303B, "Rubber303 Bass", "83f0df40-635d-4e3b-ad56-1273d7d44ead", Gs) \
    X(Re303B, "Resonant 303 Bass", "707291e2-edba-43fd-9bd2-b6e5888a4087", Gs) \
    X(ReSHBa, "Resonant SH Bass", "12e10a68-a4c4-41c8-8af8-ea2256ea94c6", Gs) \
    X(TB303S, "TB303 Square Bass", "59d53287-b04e-4417-bd11-ad35d7ecbf73", Gs) \
    X(T303DB, "TB303 Distortion Bass", "d4b0276f-8776-4bd3-9a1a-f7607ad3fd9f", Gs) \
    A(ClvBas, "Clavi Bass", Gs) \
    A(Hammer, "Hammer", Gs) \
    X(JunBas, "Jungle Bass", "effee1d9-dd11-4821-bd75-c0d8f2df3f92", Gs) \
    X(SquBas, "Square Bass", "bbe36dc7-a02c-48fd-a7e5-77718404a2ec", Gs) \
    X(SquBa2, "Square Bass 2", "e040d59e-323c-442d-a003-c3c6261af0be", Gs) \
    X(ArpBas, "Arpeggio Bass", "641b4bb3-dd9b-40cd-986b-eafdf73564ea", Gs) \
    X(HiSaBa, "Hit & Saw Bass", "14fe3fdb-4161-4315-a1ce-508d55c77302", Gs) \
    X(RinBas, "Ring Bass", "60e1e5c8-7084-4743-bf2b-54fcb6656fdf", Gs) \
    X(AtSiBa, "Attack Sine Bass", "8f980e0f-cd18-454c-b549-fc41225c4843", Gs) \
    X(OBSiBa, "OB sine Bass", "a6a3d0b7-1a2d-4510-95a5-8554d1613f3e", Gs) \
    X(AuxBas, "Auxiliary Bass", "b05aeefe-e195-4a83-af1c-f863e5f2709e", Gs) \
    X(SDB303, "303 Square Distortion Bass", "eaeca694-aa99-45ef-8fff-76c5eeea8c3a", Gs) \
    X(SD3032, "303 Square Distortion Bass 2", "aa4ca1b9-9d88-4fd9-9c53-beff80267b35", Gs) \
    X(SD3033, "303 Square Distortion Bass 3", "7de0800f-19e1-456b-81e1-78b404025bd7", Gs) \
    X(SqR303, "303 Square Rev", "445daa3d-5a61-4333-a7fe-44cbc531aa69", Gs) \
    X(Teebee, "TeeBee", "d6310b3e-49b8-4259-bcbb-9977a9c46730", Gs) \
    X(SyB201, "Synth Bass 201", "ac0b03a1-0c62-4827-9f80-357f2466404b", Gs) \
    X(ModBas, "Modular Bass", "4c0385d1-f696-4fcd-9077-1b9bf504e25d", Gs) \
    X(SeqBas, "Seq Bass", "9fc6c7a3-f454-4d1d-999b-3dc2f1a7f818", Gs) \
    X(MGBass, "MG Bass", "12fea853-25b5-4d11-81b7-efa942f8c594", Gs) \
    X(MgOcB1, "Mg Octave Bass 1", "de2389be-f071-4833-9dde-4fc43724c786", Gs) \
    X(MGOcB2, "MG Octave Bass 2", "e55d1887-f9c7-41b3-b178-d3c226274f23", Gs) \
    X(MGBlBa, "MG Blip Bass:", "8a6893b6-067c-492e-8a0a-c8fff7bfde1b", Gs) \
    X(BeFMBa, "Beef FM Bass", "930486b0-c4ed-4bd2-a49e-f9e2c5724572", Gs) \
    X(DelBas, "Delay Bass", "5e0abeb5-21c9-441a-ba88-bc8301a63a3f", Gs) \
    X(XWirBa, "X Wire Bass", "1ff4907d-52dd-42f8-96b5-804dac0df5f0", Gs) \
    X(WirBas, "WireStr Bass", "2fcac225-ec4d-49ac-90e2-ef4a2bb64cb1", Gs) \
    X(BliBas, "Blip Bass:", "7652b70b-f06f-4c64-b014-3edceb932cf3", Gs) \
    X(RubBa1, "Rubber Bass 1", "10c8db95-9479-4568-9ac6-a701577cf5e9", Gs) \
    X(SyBeBa, "Synth Bell Bass", "bcc19150-9e07-4ee6-a257-ca5f97f7918a", Gs) \
    X(OddBas, "Odd Bass", "c9cffd82-970b-43ed-8b73-09a5ccd1deec", Gs) \
    X(RubBa2, "Rubber Bass 2", "8c7126d4-acb1-4c09-82f4-23a244362fa4", Gs) \
    X(S101B1, "SH101 Bass 1", "b84c68b2-e24e-45b7-b253-911671a28bb6", Gs) \
    X(S101B2, "SH101 Bass 2", "517e7137-8e3c-4a39-b711-da2d8c6269f3", Gs) \
    X(SmoBas, "Smooth Bass", "9857e9b1-0857-4bc2-b423-2f72173c0cf6", Gs) \
    X(S101B3, "SH101 Bass 3", "5138ebd7-d6eb-460d-89c6-bff6421a22f3", Gs) \
    X(SpiBas, "Spike Bass", "7cb8cc16-41f2-4754-9a11-bc1a305dbd67", Gs) \
    X(HouBas, "House Bass:", "fbb4cd15-1fb8-45a5-858c-73080a5f41aa", Gs) \
    X(KGBass, "KG Bass", "14d5de24-0520-4661-9473-c072f42c76c5", Gs) \
    X(SynBas, "Sync Bass", "c67aacf8-8ccf-42fd-a32a-3eb05e717790", Gs) \
    X(MG5tBa, "MG 5th Bass", "35a78036-dc58-49b1-a839-35a214f581b7", Gs) \
    X(RNDBas, "RND Bass", "5808b641-fb6d-4236-92b5-1d040ec9ab7d", Gs) \
    X(WoMGBa, "Wow MG Bass", "2c9cc49f-4dd7-462e-87d3-316ab7f3168b", Gs) \
    X(BubBas, "Bubble Bass", "6be1e797-d422-40c3-8b9d-185df0e61ff1", Gs) \
    A(AttPul, "Attack Pulse", Gs) \
    X(SyBas2, "Sync Bass 2", "9ee7dae3-5e0d-44aa-99cc-b13214a7533b", Gs) \
    X(PuMiBa, "Pulse Mix Bass", "f6487e85-bd44-4ebc-85cc-5b85460a762d", Gs) \
    X(MGDiBa, "MG Distortion Bass", "a270f154-ae0b-4af3-b2c9-54542f9a13ff", Gs) \
    X(SeqBa2, "Seq Bass 2", "d03f41ba-b49c-4fb5-9435-245006dadf7d", Gs) \
    X(Bas3rd, "3rd Bass", "443e2f9c-7685-4506-aaa6-0377cdab5095", Gs) \
    X(MGOcBa, "MG Octave Bass", "801d9858-cba5-4538-97c5-56e9031ae56f", Gs) \
    X(SlEnBa, "Slow Env Bass", "11f9203a-4eca-4b02-a87b-44f308e37877", Gs) \
    X(MilBas, "Mild Bass", "8f599b48-2a8c-4a6c-af95-5e0bd3dab07c", Gs) \
    X(DiEnBa, "Distortion Env Bass", "77c2b846-282f-4639-9077-2dee5d879362", Gs) \
    X(MGLiBa, "MG Light Bass", "34f85e0b-5f81-436c-83e6-d57ea6368dd0", Gs) \
    X(DiSyBa, "Distortion Synth Bass", "ff7d3373-7e0b-4b4f-9692-3013caaf8ee6", Gs) \
    X(RisBas, "Rise Bass", "555bed09-9d94-461f-a2da-97ed9340f8b6", Gs) \
    X(CybBas, "Cyber Bass", "a4f377c7-bea6-4772-9928-aed7fa7fe5e2", Gs) \
    X(VioAtt, "Violin Attack:", "4983afe1-2420-47e4-a2a0-46482d3f2f4d", Gs) \
    X(SloVio, "Slow Violin", "81c55058-47e2-44e9-ad0c-4ed159dc6e9b", Gs) \
    X(ViolAt, "Viola Attack:", "e9246eb7-8659-4551-a895-59478da31146", Gs) \
    X(CelAtt, "Cello Attack:", "c1fd63e5-58a4-460f-95a0-139b94c48421", Gs) \
    X(TrStSy, "Tremolo Strings Synth", "f1fa117b-ae76-4f57-a90c-ad7ffe0d7671", Gs) \
    X(SloTrS, "Slow Tremolo Strings", "fb774316-142f-459c-b676-9fb0d92b994b", Gs) \
    X(SusStr, "Suspense Strings", "f425d54b-8ccc-4e14-8e4c-6be0cfeb30e1", Gs) \
    X(SusSt2, "Suspense Strings 2", "9ec51d37-5176-42dc-ae6c-66d4aad36219", Gs) \
    X(VcCoPS, "Vcs & Contrabass Pizzicato Strings", "5d283d29-b1e4-4e80-aa4b-40f62cad6d6a", Gs) \
    X(ChPiSt, "Chamber Pizzicato Strings", "abb61b8d-39e0-4729-bb20-930994f7bf46", Gs) \
    X(SyPiSt, "Synth Pizzicato Strings", "7dfb253f-17d0-41e2-86aa-7ec4b5f024de", Gs) \
    X(SolPiz, "Solo Pizzicato", "6e6482b5-d6d0-4bdd-a201-cf1ff3532b4a", Gs) \
    X(SolSpi, "Solo Spiccato", "39ede03e-6866-4ca4-a1ad-3eba4177857b", Gs) \
    X(StrSpi, "Strings Spiccato", "ebd8122b-00ca-4962-a8ff-e09e478c1014", Gs) \
    X(HrpStr, "Harp + Strings", "8d7e44b9-ae5a-409e-9d52-7dc71503831b", Gs) \
    X(HrpSyn, "Harp Synth", "f37f6a74-2b88-4988-873d-0835ce802218", Gs) \
    X(UilHrp, "Uilleann Harp", "9a052ef8-b1ea-4646-8733-857f057a4883", Gs) \
    X(SynHrp, "Synth Harp", "acd672a4-a2e8-48dd-b3ed-be3b9dbb799c", Gs) \
    X(YanQin, "Yang Qin", "0bae67d7-e438-4449-9376-cac86d22a521", Gs) \
    X(YanQi2, "Yang Qin 2", "89814371-b368-47a7-bfc4-37f67012c894", Gs) \
    X(SyYaQi, "Synth Yang Qin", "5a8bc0dd-36b1-4722-86f5-f17c704e5a53", Gs) \
    X(BriStr, "Bright Strings:", "128e4b24-6e52-491a-b5ff-81f74f7a5399", Gs) \
    X(ChaStr, "Chamber Strings", "30ed737f-3e13-4e67-88fa-f6f042475628", Gs) \
    X(CelSec, "Cello section", "3fac620f-dfd8-4ad9-ac37-a5ddbe0c7040", Gs) \
    X(BriSt2, "Bright Strings 2", "d6e03bda-1909-45be-be69-6a33a4df9c88", Gs) \
    X(BriSt3, "Bright Strings 3", "d3f930df-ca0f-4bb3-82a3-88373cf80036", Gs) \
    X(QuaStr, "Quad Strings", "e4505660-e2b4-40d8-9fe6-b3da619a4a21", Gs) \
    X(MilStr, "Mild Strings", "f8379fbb-0025-4040-9d93-b9d74b1cf066", Gs) \
    X(Orches, "Orchestra", "f773fda5-fc74-4245-9018-2d56863c7ec5", Gs) \
    X(Orche2, "Orchestra 2", "868b33b2-da41-49c3-8249-a1ad1e31c354", Gs) \
    X(TreOrc, "Tremolo Orchestra", "864c40fb-e9f8-422d-809f-5199850dcd71", Gs) \
    X(ChrStr, "Choir Strings", "603272e8-7ee7-4336-afe3-72bb7c7fc2b9", Gs) \
    X(StrHor, "Strings + Horn", "2c1c2bd8-548d-4704-9e61-047b11cb5afa", Gs) \
    X(StrFlu, "Strings + Flute", "b61ae100-3070-49b8-a68d-6d16ad016798", Gs) \
    X(ChoSt2, "Choir Strings 2", "6a975cf1-1a7c-4fe9-aa1d-f0b1615f3b9f", Gs) \
    X(ChoSt3, "Choir Strings 3", "451edf71-d8f9-4d4c-89a6-a39ff951aebe", Gs) \
    X(StStr, "St. Strings", "3923fe97-16b4-419b-b6b9-e480b7d483b7", Gs) \
    X(StStr2, "St. Strings 2", "57edbd49-671a-4901-ad86-51bf9f1a9412", Gs) \
    X(StStr3, "St. Strings 3", "25561500-bb48-43b0-8473-52b9a1455473", Gs) \
    X(Orche3, "Orchestra 3", "572139f2-d289-488f-924d-e8d875bd9651", Gs) \
    X(Orche4, "Orchestra 4", "5d0dcff9-0f8b-4b7d-af66-8ae829fd160e", Gs) \
    X(VelStr, "Velo Strings", "92f3418d-4413-4784-8bde-ceab7f7437c1", Gs) \
    X(OctSt1, "Octave Strings 1", "7c9688a9-c418-4ac1-93c7-bacfca71bfe3", Gs) \
    X(OctSt2, "Octave Strings 2", "8d8b65f5-9719-4265-ad27-1d9e4a2b89bc", Gs) \
    X(ConSec, "Contrabass Section", "fc392528-3db9-4a60-ab9c-6ed26de2e14f", Gs) \
    A(St60s, "60s Strings", Gs) \
    X(SloSt2, "Slow Strings 2", "d87c412a-47e8-42b8-b43e-f5b31de255ae", Gs) \
    X(SloSt3, "Slow Strings 3", "e203c2d4-b00d-4f39-948b-d259d1a936cd", Gs) \
    X(LegStr, "Legato Strings", "c5621b6b-79e2-4d13-916c-8e72d3bc2982", Gs) \
    X(WarStr, "Warm Strings", "ccb5ed18-6605-4967-acd2-d33b1f789955", Gs) \
    X(SySlSt, "Synth Slow Strings", "bb13c620-6e68-45e4-91fa-922ac811bf18", Gs) \
    X(SySlS2, "Synth Slow Strings 2", "88298d74-6812-4acc-976b-07e8ca10e486", Gs) \
    X(SyStCh, "Synth Strings + Choir", "0560f822-ced1-41a1-9ae3-e0bd8a7a66b0", Gs) \
    X(SyStC2, "Synth Strings + Choir 2", "e011ae4b-4969-4a06-8bee-d0c1e05d0fce", Gs) \
    X(OBStri, "OB Strings", "4f6dd928-0b2c-4c54-bef9-f115218c7426", Gs) \
    X(StaStr, "Stack Strings", "b1486d1f-e278-4588-b117-d9c9484c8762", Gs) \
    X(JPStri, "JP Strings", "01982395-88bd-41d2-b860-2353acf7eaa8", Gs) \
    X(ChoStr, "Chorus Strings", "dfe4ba10-8b34-4d3a-9d11-a1d9bc18df36", Gs) \
    X(SySt3, "Synth Strings 3", "a75e1051-297e-49d7-aeb7-9cd89683dd4a", Gs) \
    X(SynSt4, "Synth Strings 4", "eb6e5611-1cd3-4428-b5f6-cb2319aebb13", Gs) \
    X(SynSt6, "Synth Strings 6", "9d0ece75-c9cb-4921-bcc0-0216cb998134", Gs) \
    X(SynSt7, "Synth Strings 7", "0be08d5b-ed31-4444-897c-2767e22f08d7", Gs) \
    X(LofStr, "LoFi Strings", "8b8fa633-ef61-45b6-9fbe-00a843929b54", Gs) \
    X(HigStr, "High Strings", "ed81e2ed-dddf-441c-88ae-2716b83d12bf", Gs) \
    X(HybStr, "Hybrid Strings", "ac8ca595-0369-4ae3-a7d5-82ba49e99630", Gs) \
    X(TroStr, "Tron Strings", "ea5ea270-0c4f-43fc-a28e-a4ba36fea14a", Gs) \
    X(NoiStr, "Noiz Strings", "20b25f80-ddcf-4626-90c2-e5305c5fa798", Gs) \
    X(SynSt5, "Synth Strings 5", "81fb9c0b-8bb4-4bb7-aa68-8f6af17ca391", Gs) \
    X(JunStr, "JUNO Strings", "79010561-305d-481d-aaba-18ffeb772d62", Gs) \
    X(FilOrc, "Filtered Orch", "d4ec48ad-ff2f-49a0-b40a-ea3cae7fb337", Gs) \
    X(JPSaSt, "JP Saw Strings", "0a69ff6b-0d17-475b-83ee-1948723803fe", Gs) \
    X(HybSt2, "Hybrid Strings 2", "8cb6e149-8726-4ba5-8705-7069d8d3d695", Gs) \
    X(DisStr, "Distortion Strings", "6c1640e5-82b5-4ba1-9876-1472f115569f", Gs) \
    X(JuFuSt, "JUNO Full Strings", "e74438e7-b37c-412a-aa65-7e128d1d2507", Gs) \
    X(AirStr, "Air Strings", "4b0cef05-5016-4652-b4de-eee54c31ee52", Gs) \
    X(AtSySt, "Attack Synth Strings", "c702893c-107c-4823-bb08-2b173e00bca8", Gs) \
    X(StrStr, "Straight Strings", "dbc3a8ba-7280-45ad-944e-b59ee7aaee39", Gs) \
    X(SyChAa, "Synth Choir Aahs", "64db0c8a-cf1a-4816-8585-404b4c45c142", Gs) \
    X(MelCho, "Melted Choir", "380a01ef-6e9d-4fae-8bdb-7bfd7cd2d76f", Gs) \
    X(ChuCho, "Church Choir", "9e3a65c8-9c77-43a9-b6d5-83b9b9a290a5", Gs) \
    X(BoyCh1, "Boys Choir 1", "dde7d54d-fb45-4716-b878-d089bd863c11", Gs) \
    X(BoyCh2, "Boys Choir 2", "21b49249-ae70-43af-851d-4500776b8df8", Gs) \
    X(SyBoCh, "Synth Boys Choir", "da1e5938-0d9c-4f99-acd2-af90c7d152b2", Gs) \
    X(RicCho, "Rich Choir", "e27811d6-ed70-401d-951e-aa65ea9931d3", Gs) \
    X(ChoHah, "Choir Hahs", "d27863de-6c00-481d-97af-bf7431fb470e", Gs) \
    X(ChoLah, "Chorus Lahs", "dd2188ac-a57c-4e46-8c5b-af7042d2b034", Gs) \
    X(ChoAa2, "Chorus Aahs 2", "b7c4264c-8e0d-4434-9065-337435b1bf73", Gs) \
    X(MaAaSt, "Male Aah + Strings", "ce1acfb3-1ee2-4ac2-84a3-b9c1903ba70d", Gs) \
    X(ChoOoh, "Chorus Oohs", "a951a3f9-b27f-4be7-9092-030d6f1c9173", Gs) \
    X(VoiOo2, "Voice Oohs 2", "d5893371-c432-4f90-8308-382707ad4d47", Gs) \
    X(ChoOo2, "Chorus Oohs 2", "96efa44e-920a-4857-b229-c1af6915d169", Gs) \
    X(OoCoM7, "Oohs Code Maj7", "8431df8b-1b2d-47eb-877f-4792fe9e151a", Gs) \
    X(OoCoS4, "Oohs Code Sus4", "1eba32a0-0734-42da-93b9-a8c97af0e7bd", Gs) \
    X(JazSca, "Jazz Scat", "37b6049f-dcaf-4e4b-9cd0-cd451a8d1f44", Gs) \
    X(VoiDah, "Voice Dahs", "cc6f95f8-2f93-4335-9286-bbac23e2069d", Gs) \
    X(JaVoDa, "Jazz Voice Dat", "16fafa90-3c4b-4803-9629-f0ff17a01757", Gs) \
    X(JaVoBa, "Jazz Voice Bap", "f5145c6d-8cd4-4b6f-a090-25080ef71326", Gs) \
    X(JaVoDo, "Jazz Voice Dow", "a7d4be41-c730-460e-aefd-85b72026124b", Gs) \
    X(JaVoTh, "Jazz Voice Thum", "644f3f5e-09f5-4935-9c1c-45ee960b141d", Gs) \
    X(VoLaFe, "Voice Lah Female", "e548b202-58a3-4ba3-a6a6-4bb457af789a", Gs) \
    X(ChLaFe, "Chorus Lah Female", "1a2d38d2-6eff-481a-b604-6d38f3a50bb2", Gs) \
    X(VoLuFe, "Voice Luh Female", "35ca6492-146d-470e-9f99-d8c22494e0d8", Gs) \
    X(ChLuFe, "Chorus Luh Female", "a00fbe5f-9ff7-4b79-8c26-d3fdfba21d19", Gs) \
    X(VoiLaF, "Voice Lan Female", "da555dca-bddd-492a-93db-dff455086485", Gs) \
    X(ChoLaF, "Chorus Lan Female", "1cac9379-6d02-4514-baac-7efdfcaab45e", Gs) \
    X(VoAaFe, "Voice Aah Female", "653920f5-a039-4b54-895f-2406614ad12e", Gs) \
    X(VoUuFe, "Voice Uuh Female", "be35f048-87d9-45e6-a117-9240b0602827", Gs) \
    X(FeLaLa, "Female Lah & Lan", "f4095555-20cc-450f-ad55-a7cde098d1a2", Gs) \
    X(VoWaMa, "Voice Wah Male", "c413d4e0-4abc-4cfd-94f8-1add24bf8481", Gs) \
    X(ChWaMa, "Chorus Wah Male", "610922f5-053d-4fa0-a8e0-96afcd000cc7", Gs) \
    X(VoWoMa, "Voice Woh Male", "1824e0ff-5413-47c8-8122-e1cd64414ee7", Gs) \
    X(ChWoMa, "Chorus Woh Male", "91380361-4e90-4749-8d1e-904e74f92801", Gs) \
    X(VoAaMa, "Voice Aah Male", "a556d776-d9df-4875-b15b-717ee8bf07bd", Gs) \
    X(VoOoMa, "Voice Ooh Male", "5ebbfe88-ac06-48a5-9411-fd630a1b3f62", Gs) \
    A(Hummin, "Humming", Gs) \
    X(SynVo2, "Synth Vox 2", "23b8d13c-11f1-442b-9148-a61637d60ec0", Gs) \
    X(SynVo3, "Synth Vox 3", "00ee0fc0-3990-4680-9c35-58322610a775", Gs) \
    X(SynVoi, "Synth Voice", "b6549911-4062-4d62-9f7c-26ae3eb7fe9b", Gs) \
    X(SilNig, "Silent Night", "db1dcf9e-c578-4b91-8eb7-e125aadfe606", Gs) \
    X(SynVc2, "Synth Voice 2", "f05826f5-7e6a-431b-8e23-5386a2e76c5b", Gs) \
    X(VP330C, "VP330 Choir", "ead33ae9-e564-43e5-9869-49f1910183c2", Gs) \
    X(VinCho, "Vinyl Choir", "a43c0dff-9eb5-4a4f-9b90-e695c141aae6", Gs) \
    X(JX8PVo, "JX8P Vox", "2b731f8b-a467-4e21-a2d2-76cc9aad95ec", Gs) \
    A(AnaVoi, "Analog Voice", Gs) \
    X(BasHit, "Bass Hit", "0b524ac0-fdf0-479a-aaad-1b71ef982bd8", Gs) \
    A(Hit6th, "6th Hit", Gs) \
    A(EurHit, "Euro Hit", Gs) \
    X(ImpHit, "Impact Hit", "b20dd8db-deec-44cc-b936-8e1e58681a7b", Gs) \
    X(PhiHit, "Philly Hit", "7230bcb5-b48a-438f-833b-efa3a552420f", Gs) \
    X(DouHit, "Double Hit", "0801006d-3ce8-4469-a8f2-4eaa33916be7", Gs) \
    X(PerHit, "Percussion Hit", "ce037e07-3fe1-4dd4-8e21-629f95db6e8e", Gs) \
    X(ShoWav, "Shock Wave", "e33291ca-f0bb-4e03-9f1b-71aad97762e2", Gs) \
    X(BouHit, "Bounce Hit", "05881b19-bf19-48ca-bbe4-2b35c68ef581", Gs) \
    X(DriHit, "Drill Hit", "8540be56-e9b5-4663-935f-715801a90f8d", Gs) \
    X(ThrHit, "Thrill Hit", "5c13da27-39c8-4760-94bb-df66a05623b6", Gs) \
    X(LoFiRa, "Lo Fi Rave", "18878b19-a4b0-4966-9a7a-962fa2d08050", Gs) \
    X(TecHit, "Techno Hit", "7a93ddc8-9c6a-43ad-90a4-9754c8bbb7a8", Gs) \
    X(DisHit, "Distortion Hit", "13b0eb9a-3db2-4918-87ea-3efc1da4d8b0", Gs) \
    X(BamHit, "Bam Hit", "d66102b3-1b47-4970-beb0-3e8e21d9cc6b", Gs) \
    X(BitHit, "Bit Hit", "a2fc3766-7fe6-4783-b114-dbead0b978fa", Gs) \
    X(BimHit, "Bim Hit", "91da5647-dc55-42e6-bba0-968d7e89721e", Gs) \
    X(TechHi, "Technorg Hit", "5ddbfd77-5657-4f04-8749-07b499ee7024", Gs) \
    X(RavHit, "Rave Hit", "eab86ed5-3ec2-44e3-bbac-fe94fb62b3c9", Gs) \
    X(StrHit, "Strings Hit", "611b9eb6-0b7e-406d-a2b9-7a8be0ccaf1c", Gs) \
    X(StaHit, "Stack Hit", "9b9e5365-8790-44e7-8cf8-799e73f92483", Gs) \
    X(IndHit, "Industry Hit", "99c48638-338a-4bdf-96ca-a06bbbe52dd3", Gs) \
    X(ClaHit, "Clap Hit", "b8d6e7fc-616a-49d2-a2e9-71269a99cfaf", Gs) \
    X(Trump2, "Trumpet 2", "68da9695-e848-49c5-98db-5393529aa631", Gs) \
    X(Trumpt, "Trumpet:", "00ebbadf-54b0-44c4-9a48-416a1a1ff56c", Gs) \
    X(DarTru, "Dark Trumpet", "0ca77c6a-d5d6-4c8f-ae9f-b3ce4fdc323a", Gs) \
    X(TruNoi, "Trumpet & Noise", "0fddffdf-84cc-4c6c-9c09-846a944face4", Gs) \
    X(FluHor, "Flugel Horn", "781b0217-14f6-4891-9d1f-41685051bfa0", Gs) \
    X(Tru4th, "4th Trumpets", "5a0963c4-65d9-4b0c-85c2-5b45b1776960", Gs) \
    X(BrTrpt, "Bright Trumpet", "18614b7d-368a-4cbf-820d-640fbad49124", Gs) \
    X(WarTru, "Warm Trumpet", "f1c89cf7-ba88-4d3b-ac56-96a2d51e50ef", Gs) \
    X(WarTr2, "Warm Trumpet 2", "35f3c47b-c7f2-4687-9994-85dc4e07367e", Gs) \
    X(TwiTru, "Twin Trumpet", "21c4e72b-fde6-4772-bd24-675d605dda6c", Gs) \
    X(SynTru, "Synth Trumpet", "09cba527-23f1-4ae6-b913-3282f57c3238", Gs) \
    A(Tromb2, "Trombone 2", Gs) \
    X(TwiTro, "Twin Trombones", "5559eafc-cdb2-4302-b825-879b88292230", Gs) \
    X(TroTub, "Trombones & Tuba", "e2e70ba5-f437-474a-a07c-5afd36e240e1", Gs) \
    A(BrTrbn, "Bright Trombone", Gs) \
    X(BasTro, "Bass Trombone", "4a105da7-8acd-41a4-8c24-c3d94ee10691", Gs) \
    X(Euphon, "Euphonium", "167b5bc2-48cd-49ad-a265-d8030de8a849", Gs) \
    X(Tuba2, "Tuba 2", "88e50517-2ebc-4e57-8baf-95ef1556a964", Gs) \
    X(TubHor, "Tuba + Horn", "8002f386-db12-4a88-b052-f59898ca6ab8", Gs) \
    X(CuMuTr, "Cup Muted Trumpet", "1904a014-11d9-4005-affd-74f9b096bb49", Gs) \
    A(MutTr2, "Muted Trumpet 2", Gs) \
    X(MutTr3, "Muted Trumpet 3", "7873a750-371a-426c-b276-ff1634bf8025", Gs) \
    X(MutHor, "Muted Horns", "c720cd5f-853d-4591-867b-7ddd86e976f8", Gs) \
    X(FreHo2, "French Horn 2", "b4994c26-e68d-430a-89e2-c712b3a4fe27", Gs) \
    X(HorOrc, "Horn + Orchestra", "c4101d5c-bc80-467c-8c51-92a430960af3", Gs) \
    X(WiFrHo, "Wide French Horns", "bc8c2571-f0b3-4c97-9103-6914cda9c539", Gs) \
    X(FrHoSl, "French Horn Slow:", "9469c1a1-7863-475e-bf41-db19ec801bfc", Gs) \
    X(DuaHor, "Dual Horns", "028b7f53-bd79-4f1d-ad2d-c865bb64a7e7", Gs) \
    X(SynHor, "Synth Horn", "c8bbbb07-d9d6-4492-afa7-2f99d02862bf", Gs) \
    X(FrHoRi, "French Horn Rip", "65fffbba-4e37-4a8e-990f-61494d0e0f74", Gs) \
    X(BraFor, "Brass Fortissimo", "fce116a7-f1a9-4bcc-a111-1dc7868cea91", Gs) \
    X(BonSec, "Bones Section", "c5099213-1a41-4935-bf67-2dfb3d31a93c", Gs) \
    X(SyBrFo, "Synth Brass Fortissimo", "a959db25-caab-48b8-9757-802627f4830a", Gs) \
    X(QuaBr1, "Quad Brass1", "2c667a28-b763-4dfe-b1db-7c19669d3e2c", Gs) \
    X(QuaBr2, "Quad Brass2", "e89fa32a-a745-400d-92f0-36b0e003ea69", Gs) \
    X(Brass2, "Brass 2", "3f3f0d89-a8c4-4367-b583-255df92161e8", Gs) \
    X(Brass3, "Brass 3", "1b8d9c53-2740-420b-ab8a-8b4e4fcf9020", Gs) \
    X(BraSfo, "Brass Sforzando", "472e8634-0d64-4095-a8c1-bd3d2cea8968", Gs) \
    X(BraSf2, "Brass Sforzando 2", "973b8149-bea1-472d-bf58-8d02391dff9b", Gs) \
    X(FaPoBr, "Fat Pop Brass", "afe759e0-d68d-4091-abb0-aea9422e1a0e", Gs) \
    X(BraFal, "Brass Fall", "e270ca17-6dba-43f8-89ec-0d275aa22358", Gs) \
    X(TruFal, "Trumpet Fall", "0ad67ad0-c305-4e31-81ee-4a144991c93f", Gs) \
    X(OctBra, "Octave Brass", "660808db-687e-4fe1-a757-a115a422a6eb", Gs) \
    X(BraRee, "Brass + Reed", "802cfb33-837e-4cc9-a98d-5b38cdeaad40", Gs) \
    X(FatRee, "Fat + Reed", "5e7b809c-3781-4c93-9153-95bb651e0a5b", Gs) \
    X(OrcBra, "Orchestra Brass", "7dbf6116-71f3-4f95-8d6e-fca98e888431", Gs) \
    X(OrcBr2, "Orchestra Brass 2", "6cc6ca9d-8194-4453-9c66-5e640e031b8d", Gs) \
    X(SeFaPB, "Section Fat Pop Brass", "c25d9915-68fc-4ac6-96fa-ba0ce962b8e7", Gs) \
    X(SeOrBr, "Section Orchestra Brass", "24cef450-2567-4810-8bb9-53829faa455c", Gs) \
    X(SeOrB2, "Section Orchestra Brass 2", "ccd932dd-4309-4576-878e-7b5988a0e0ee", Gs) \
    X(SeOrB3, "Section Orchestra Brass 3", "221fac06-bc85-4c0c-953f-4a3e78ab3fd7", Gs) \
    X(JunBra, "JUNO Brass", "4bcf6e24-2a3e-4281-a69c-60c4d466ee94", Gs) \
    X(StaBra, "Stack Brass", "3700084e-c716-401c-9cd4-18532ec87a44", Gs) \
    X(SH5Bra, "SH-5 Brass", "6571676b-1a36-4dfe-801f-ce92e132df41", Gs) \
    X(MKSBra, "MKS Brass", "4669aab9-d869-49bd-a3ee-33076d4b8a0c", Gs) \
    A(JumBrs, "Jump Brass", Gs) \
    X(ProBra, "Pro Brass", "914ce514-e6b4-4cbb-baa3-712c730a304f", Gs) \
    X(P5Bras, "P5 Brass", "6a37cfac-260f-4e87-b482-ec71ec6358d0", Gs) \
    X(OrSyBr, "Orchestra Synth Brass", "4c74dc07-a2fa-41e5-86b8-4b868131d674", Gs) \
    X(OcSyBr, "Octave Synth Brass", "7397fc18-d973-43ea-baba-9ce696259eba", Gs) \
    X(HybBra, "Hybrid Brass", "b80b7d04-d2ea-4069-8d77-b424dbc8dabd", Gs) \
    X(OcSyB2, "Octave Synth Brass 2", "d79a06a0-c928-449c-9747-98470b179433", Gs) \
    X(BPFBra, "BPF Brass", "3894d497-901a-41b2-9252-9450b582b412", Gs) \
    X(SofBra, "Soft Brass", "5d5920d7-c9dc-4268-8b90-5f4c4ec2cc2f", Gs) \
    X(WarBra, "Warm Brass", "5f9349e2-f3ca-40b1-9213-90ca1e385935", Gs) \
    A(SynBr3, "Synth Brass 3", Gs) \
    X(SyncBr, "Sync Brass", "b5e9323f-5d4d-4a08-b19e-eb6ed9cf88c7", Gs) \
    X(FaSyBr, "Fat Synth Brass", "d93ab1b9-29ae-4fb0-bea2-e956d49568b7", Gs) \
    X(DeSyBr, "Deep Synth Brass", "04f81a62-b3cd-432c-b87e-a3fffb2de0c6", Gs) \
    X(SyBrSf, "Synth Brass sfz", "0660d113-0a5a-46f1-a380-2eb594c2b7ed", Gs) \
    X(OBBras, "OB Brass", "3303aaac-083e-405e-b71c-194f12106f85", Gs) \
    X(ResBra, "Resonant Brass", "28c14876-a0a8-4d0a-9762-a3cf122c373d", Gs) \
    X(DiSqBr, "Distortion Square Brass", "c38654c9-4409-4edc-a1f4-1fec31969f50", Gs) \
    X(J8000S, "JP8000 Saw Brass", "3b148781-8b6a-4085-b8ba-ebae095455df", Gs) \
    X(VelBr1, "Velo Brass 1", "5b635e5b-6537-451e-929b-bc1cf058c75c", Gs) \
    X(Transb, "Transbrass", "30ebe253-3d9e-41f2-bc5e-c7da78d55115", Gs) \
    X(SoSaEx, "Soprano Sax Expressive", "2e7c97e5-2b66-40e7-847c-736f68760c14", Gs) \
    X(AlSaEx, "Alto Sax Expressive", "bdc249a4-b8b0-419a-93d2-760f482959c3", Gs) \
    X(GroSax, "Grow Sax", "5662c1d6-8f82-45c9-aa39-276bdff6db71", Gs) \
    X(AlSaTr, "Alto Sax + Trumpet", "dd0221c5-9d50-4354-8b42-3f07271eb93a", Gs) \
    X(SaxSec, "Sax Section", "002ac10b-d1a6-4320-a9f5-9ebedc71aa9e", Gs) \
    X(TenSx, "Tenor Sax:", "ee06123a-7733-4010-894e-db67706972f4", Gs) \
    X(BrTnS2, "Breathy Tenor Sax:", "85728442-a910-4d71-b5f1-c88d1d32c1d9", Gs) \
    X(SyTeSa, "Synth Tenor Sax", "cd5f18d5-fbdc-4682-a1e2-27e177f4cbb8", Gs) \
    X(BarSx, "Baritone Sax:", "b9cb5deb-fbb3-41f5-bf5e-7e5e109df1dc", Gs) \
    X(BaTeSa, "Baritone & Tenor Sax", "b97b8836-e55c-4429-afaf-85ad16b35a89", Gs) \
    X(OboExp, "Oboe Expressive", "2f2e7425-7029-4d10-98ce-6d435170755d", Gs) \
    X(MulRee, "Multi Reed", "68c676d1-e80e-4dec-b214-fb6a18d1c66c", Gs) \
    X(BsClar, "Bs Clarinet", "2d68b58b-50aa-4d33-9487-e335fa323892", Gs) \
    X(MulWin, "Multi Wind", "fa08c6d7-a978-416f-91c9-505d18f5d178", Gs) \
    X(QuaWin, "Quad Wind", "f87240a6-58b3-44b4-a6a1-364701875ce0", Gs) \
    X(Picclo, "Piccolo:", "56070713-3f0c-4b83-a22d-84a0226c4e18", Gs) \
    X(Nay, "Nay", "c82d6fa0-c8b3-4807-a93c-b143ef0d0f74", Gs) \
    X(NayTre, "Nay Tremolo", "143c00e2-5be2-452e-b30b-c84da886fe60", Gs) \
    X(Di, "Di", "f7bbf981-b590-40f7-91b9-2c62d74ef249", Gs) \
    X(Flute2, "Flute 2:", "23dee93f-da31-4410-88fd-a2fc486c9ccb", Gs) \
    X(FluExp, "Flute Expressive", "d6cad630-8788-4fc8-9592-406dd780745a", Gs) \
    X(FluTra, "Flute Travelso", "a7409c38-0fab-421e-92d0-a58821606247", Gs) \
    X(FluVio, "Flute + Violin", "63f42a9d-6304-41a7-a295-b0af56a2207e", Gs) \
    X(PipRee, "Pipe & Reed", "685d5b41-ff93-4c8f-b304-db3c08f6ca24", Gs) \
    X(TroFlu, "Tron Flute", "079b5f14-8ccf-4d7c-b1b0-f4161f980b4a", Gs) \
    X(IndFlu, "Indian Flute", "d059c24f-414c-48c6-adc9-e7d6cd8804d6", Gs) \
    X(Kawala, "Kawala", "5c2baf9b-726a-4171-aa21-6817a562f04c", Gs) \
    X(Zampon, "Zampona", "de5c5cb8-975b-49b2-9739-87c07c94a666", Gs) \
    X(ZamAtt, "Zampona Attack", "7122a8f9-bb06-4bae-a65c-a66ddba38a12", Gs) \
    X(TinWhi, "Tin Whistle", "ee7aeb7a-0950-42df-8e8f-675ebe3a05c1", Gs) \
    X(TiWhNm, "Tin Whtstle Nm", "fe5e04fd-11bc-4ee8-8bc0-9089c16125e4", Gs) \
    X(TiWhOr, "Tin Whtstle Or", "973eb94b-d4ce-4d7c-9689-b0f7fbfb81ef", Gs) \
    X(Shaku, "Shakuhachi:", "0821c8a3-40c1-4004-b748-ebda5cd8579d", Gs) \
    X(Whist2, "Whistle 2", "1c53a256-47fe-4bb2-aff5-3be39a02abd6", Gs) \
    X(MGSqua, "MG Square", "19a71bbe-52a1-40d8-b8f3-407345a04279", Gs) \
    X(HolMin, "Hollow Mini", "d42bc677-40b0-4046-ba42-d448bce1c26c", Gs) \
    X(MellFM, "Mellow FM", "6b5df502-2792-4b8a-9bbe-5a7fa662b8ac", Gs) \
    X(CCSolo, "CC Solo", "08e01766-8fb1-4b16-a8e9-16844eecc823", Gs) \
    X(Shmoog, "Shmoog", "1359e82a-39f1-4b20-b880-a7567176cd69", Gs) \
    X(LMSqua, "LM Square", "dae7d043-7a45-4929-bfe4-7b6ded63065e", Gs) \
    X(J8000T, "JP8000 TWM", "6f5e923d-0fd8-43ba-9d44-f273cd0cf81d", Gs) \
    X(Si2600, "2600 Sine", "2154a01f-e178-48bd-bd71-96b7e51ee127", Gs) \
    X(SinLea, "Sine Lead", "b7ed1ceb-79df-496a-bcdc-f3e8ffee32d5", Gs) \
    X(KGLead, "KG Lead", "3bea94f5-0553-4e98-a8a9-3de1ec0e079e", Gs) \
    X(TwiSin, "Twin Sine", "8c8a0450-92f8-46ca-88cc-4c65c9799960", Gs) \
    X(P5Squa, "P5 Square", "87464302-e316-4c81-afd7-c22cff3abecb", Gs) \
    X(OBSqua, "OB Square", "ff31dd48-c547-4dc2-b10c-e4e48b1c68ea", Gs) \
    X(JP8Squ, "JP-8 Square", "3626d8d1-6681-4090-bdbc-d266036bdbec", Gs) \
    X(DisSqu, "Distortion Square", "236c0fed-7b58-45d5-ba15-2b469393b959", Gs) \
    X(SD3031, "303 Square Distortion 1", "f032fcaa-23a2-4775-8faf-a7057855bdf6", Gs) \
    X(Di3032, "303 Square Distortion 2", "e99a078f-97da-4f53-a24e-f928ba2df2de", Gs) \
    X(MiS303, "303 Mix Square", "83d0fcec-0f0f-449c-a414-c525da77e3d2", Gs) \
    X(DuSqSa, "Dual Square & Saw", "ae0c566d-c386-4aa9-9b35-4f4bf8c8c7d3", Gs) \
    X(PulLea, "Pulse Lead", "e3ae1875-8889-41f8-9942-e2fb13ff49f7", Gs) \
    X(JP8PL1, "JP8 Pulse Lead 1", "022a7eae-aa6f-4737-90d1-03b8f6687807", Gs) \
    X(JP8PL2, "JP8 Pulse Lead 2", "913d3247-863e-4bd5-add0-6c54f5a8c6e7", Gs) \
    X(MGRePu, "MG Resonant Pulse", "1f590ab1-2eea-4a89-9b56-8cd01259f9eb", Gs) \
    X(JP8PL3, "JP8 Pulse Lead 3", "caa70083-10d7-4bcd-be67-ff9b2dd30fef", Gs) \
    X(RiL260, "260 Ring Lead", "04cd1a43-66e1-4afe-b6fc-3254b22b2563", Gs) \
    X(DiL303, "303 Distortion Lead", "37c3228c-8cfc-4d7d-98c3-3158e267c889", Gs) \
    X(J8000D, "JP8000 Distortion Lead", "ff52d377-0907-4606-8aa8-81791d73443c", Gs) \
    X(HiSiLe, "HipHop Sin Lead", "1d8860af-390a-4bb1-b1f1-aa7b9353605e", Gs) \
    X(HiSqLe, "HipHop Square Lead", "7eced399-1f0c-4f70-8007-62bae90dd9e9", Gs) \
    X(HiPuLe, "HipHop Pulse Lead", "950c5bb0-eb6b-421d-b030-c98dd9d2d3de", Gs) \
    X(FluPul, "Flux Pulse", "6fdd9619-6aef-4b6d-82aa-0b0175bbf7ae", Gs) \
    X(OB2Saw, "OB2 Saw", "96fd07bb-3030-41ef-a5ad-ec787e7cd402", Gs) \
    X(PulSaw, "Pulse Saw", "a0625781-9b99-4086-a9d8-c57795d319d5", Gs) \
    X(FeliGR, "Feline GR", "d17a6cd1-1f75-4cf7-a94e-65bacc5f9c1c", Gs) \
    X(BigLea, "Big Lead", "ba65356f-ac8b-4450-ba29-b239c6202ec6", Gs) \
    X(VelLea, "Velo Lead", "d23abac2-31ec-44a0-ad7e-d4ccc35b2210", Gs) \
    X(GR300, "GR-300", "1e312120-c6b6-4cfe-ab16-495c030b064c", Gs) \
    X(LASaw, "LA Saw", "b25aaee1-80ed-4ad0-8dfc-a78bf0093894", Gs) \
    X(DocSol, "Doctor Solo", "218ccf23-bfc1-494f-9be7-203edd5dc3c6", Gs) \
    X(FatSwL, "Fat Saw Lead", "fab38dc3-7327-4455-91ff-1dff33265c5a", Gs) \
    X(JP8000, "JP8000 Saw", "804b8bcc-45da-47a6-9cbd-05702116c8b8", Gs) \
    X(D50FaS, "D-50 Fat Saw", "66f28ab6-9658-4bf8-85b5-e46c856c1bf5", Gs) \
    X(OBDoSa, "OB Double Saw", "65d43805-8ad8-47f7-996e-02f8b398745c", Gs) \
    X(JPDoSa, "JP Double Saw", "8bf1b0bb-2921-4a10-b972-ef3357316201", Gs) \
    X(FaSaL2, "Fat Saw Lead 2", "1e131ef3-74a3-4c78-b1c9-b5222f37de41", Gs) \
    X(JPSuSa, "JP Super Saw", "016802b1-491e-44df-9184-3f1ca63a6683", Gs) \
    X(WasSyn, "Waspy Synth", "ba9916ca-0ab2-4cec-a2e1-62cc498f2500", Gs) \
    X(PMLead, "PM Lead", "27af7867-8740-463b-883a-0e03de487faa", Gs) \
    X(CSSaLe, "CS Saw Lead", "675fe21f-105f-4f6f-8689-85aa226c56d4", Gs) \
    X(MGSaw1, "MG Saw 1", "ba38a46a-a3b5-4449-a0bb-67020a550f92", Gs) \
    X(MGSaw2, "MG Saw 2", "744cf21e-942b-4269-9191-d99642f3754c", Gs) \
    X(OBSaw1, "OB Saw 1", "99cf57ab-1a18-417f-b59f-582b2368e068", Gs) \
    X(OBSaw2, "OB Saw 2", "489c797c-46a7-422e-9327-2fe475b039ed", Gs) \
    X(D50Saw, "D-50 Saw", "fb311370-bbdd-4a24-82c3-9fcbb3f47c95", Gs) \
    X(SH101S, "SH-101 Saw", "16776c2f-d4ef-4450-b9e8-83724169d3bd", Gs) \
    X(CSSaw, "CS Saw", "e953f78b-eb9a-40d1-9ce3-9e82acb5b6d2", Gs) \
    X(MGSaLe, "MG Saw Lead", "074173c8-f98a-4a03-8abc-b8b68c58bd6f", Gs) \
    X(OBSaLe, "OB Saw Lead", "5381dc2a-3dbc-4bb0-b412-d4e47744125d", Gs) \
    X(P5SaLe, "P5 Saw Lead", "42508515-2183-40c9-bb5f-973f85627d3b", Gs) \
    X(MGUnis, "MG unison", "35fda808-4f5a-4f8a-a9fd-5ff80a717785", Gs) \
    X(OctSwL, "Octave Saw Lead", "36a03548-6bd8-49a3-94aa-f59be52ba065", Gs) \
    X(NatLea, "Natural Lead", "9d54e2a6-9aa4-4bd5-b55d-f842b8fb6915", Gs) \
    X(SeqSa1, "Sequence Saw 1", "81e46285-7846-4d3a-98b2-3d9c30b134e5", Gs) \
    X(SeqSa2, "Sequence Saw 2", "77216046-a232-4434-ad2f-83f822823ab8", Gs) \
    X(ResSaw, "Resonant Saw", "69b0ae75-354e-4fb4-add5-5327ea344f4c", Gs) \
    X(CheSa1, "Cheese Saw 1", "ee9cd85c-4ea1-420d-9e46-b35e4e1f5b30", Gs) \
    X(CheSa2, "Cheese Saw 2", "cf20fa82-6c44-4c73-88fd-79961a621144", Gs) \
    X(RhySaw, "Rhythmic Saw", "ec85451c-d5fb-4e87-b3e6-bf8a4b133924", Gs) \
    X(SeqSaw, "Sequenced Saw", "eab0d467-f163-4a3a-81a8-1740dc9be9b5", Gs) \
    X(TecSaw, "Techno Saw", "32622423-3659-4eeb-8165-5bfd16e43d42", Gs) \
    X(VenSyn, "Vent Synth", "24092ac4-3cea-4e76-a4ef-fcb1d0c635c9", Gs) \
    X(PuPaLe, "Pure Pan Lead", "42d1d202-660d-4dda-8f00-d314153dc79d", Gs) \
    X(LMPuLe, "LM Pure Lead", "b060ffdb-16f8-492c-afc9-6a6c9842eb76", Gs) \
    X(LMBlLe, "LM Blow Lead", "932f2b1e-1059-4b18-8dab-29ff3acd882d", Gs) \
    X(TBLead, "TB Lead", "4ec4f774-812b-401c-8a70-fbedaa8db061", Gs) \
    X(HybLea, "Hybrid Lead", "bcb91695-c3fa-47d1-bd83-fd102904809e", Gs) \
    X(UnSqLe, "Unison Square Lead", "5c4568b5-a83e-4725-8e2f-be1686fac329", Gs) \
    X(FaSoLe, "Fat Solo Lead", "9330d6fe-f305-4788-8cb0-626b4d8ee0f8", Gs) \
    X(ForLea, "Forceful Lead", "bdb41f6b-4eba-45b3-8813-82b8de0e52b7", Gs) \
    X(OcUnLe, "Octave Unison Lead", "2cbd0697-f901-43b0-a645-ff76901f7716", Gs) \
    X(UnSaLe, "Unison Saw Lead", "6c64aa5a-2129-4628-981c-820063ad5379", Gs) \
    X(MadLea, "Mad Lead", "5be37cdd-d57b-4fe6-85df-f9f24721170d", Gs) \
    X(CroLea, "Crowding Lead", "07b9d12e-3ef0-4684-8f16-a4782c2b6a01", Gs) \
    X(DouSqu, "Double Square", "355ddc8c-72f1-4001-bd8f-a0f82b91c794", Gs) \
    X(WirLea, "Wire Lead", "48f90b6d-1861-416a-8294-f2f9f9a6590f", Gs) \
    X(FBChar, "FB. Charang", "7bf0f8ab-a2b9-49db-85ee-dae5621dcc32", Gs) \
    X(FaGRLe, "Fat GR Lead", "d1f51cc2-0bd0-4e72-98d3-e7230acb81da", Gs) \
    X(WiGRLe, "Windy GR Lead", "e6c4d589-18b5-4ac9-9f3f-5cba28d9fd04", Gs) \
    X(MeGRLe, "Mellow GR Lead", "c925cb1d-c66f-4a21-8ce9-447f28df3f83", Gs) \
    X(GRPuls, "GR & Pulse", "84b151f2-7cce-4c98-b344-ffc3f46a8b81", Gs) \
    X(DisLea, "Distortion Lead", "c109d1d5-b3eb-42c2-b37d-4d8b1f7ffb21", Gs) \
    X(AciGu1, "Acid Guitar 1", "0f27211d-8439-4740-9712-4cb16ec2d964", Gs) \
    X(AciGu2, "Acid Guitar 2", "9e92d6b7-6f36-46d7-9ef7-a0a51866feee", Gs) \
    X(DaDiGu, "Dance Distortion Guitar", "caf4f1cc-e49a-443f-b093-0d5969563644", Gs) \
    X(DaDiG2, "Dance Distortion Guitar 2", "6910cf80-a96f-45db-aaaa-fd0047911e24", Gs) \
    X(P5SyLe, "P5 Sync Lead", "cb126bfb-b34b-4246-b000-9c3ddaa17ee3", Gs) \
    X(FatSyn, "Fat SyncLead", "e9182de5-6bbf-42e3-8559-f894c2b3af38", Gs) \
    X(RocLea, "Rock Lead", "c24dd716-ebce-480e-9c6e-a0b4b871df4c", Gs) \
    X(DeSy5t, "5th Deca Sync", "03222d7b-00fd-4a39-9ee7-7d00bc4df39c", Gs) \
    X(DirSyn, "Dirty Sync", "95c68a4a-1496-4146-a1e5-f0eacbd9386b", Gs) \
    X(DuSyLe, "Dual Sync Lead", "ae653c78-238b-418b-9f22-db424f9264bc", Gs) \
    X(LABrLd, "LA Brass Ld", "00b73862-4531-4dfb-bc1f-12f5e969cf71", Gs) \
    X(JuSuOs, "JUNO Sub Oscillator", "97125fd0-b570-4d38-b603-aae297d6b8a0", Gs) \
    X(SO2600, "2600 Sub Oscillator", "37c2e336-37dc-4b29-b2dd-7f0ccd0421db", Gs) \
    X(J8000F, "JP8000 Fd Oscillator", "dae721de-c766-4ac9-b8d3-8f1c754c438f", Gs) \
    X(SolVo2, "Solo Vox 2", "d7b14dc5-8f7e-4198-8850-7fc345cbec8d", Gs) \
    X(VoxLea, "Vox Lead", "5f224331-5d6c-4d39-b7f9-5203988d3d8d", Gs) \
    X(LFOVox, "LFO Vox", "16991e79-4040-4c02-ac62-a7eee84eeaf8", Gs) \
    X(VoxLe2, "Vox Lead 2", "ac9004eb-8bcd-4d33-b5bc-22ae10e8fcc9", Gs) \
    X(BigFiv, "Big Fives", "ff91eaec-4e80-475f-9e34-0a2178999194", Gs) \
    X(Lea5th, "5th Lead", "518588ed-e486-4cdb-8cc1-3fea51ee5288", Gs) \
    X(AnCl5t, "5th Ana.Clav", "ec6b077a-cce9-4966-8215-1132e13dbe10", Gs) \
    X(Pul5th, "5th Pulse", "9b538910-8dc7-4da9-8ff8-f381d61bc271", Gs) \
    X(JP5tSa, "JP 5th Saw", "2f4c15c6-fcf7-425d-848d-cee4abb9ea08", Gs) \
    X(J80005, "JP8000 5th FB", "a4c94ab8-14b4-43e0-940e-7d765a4017ab", Gs) \
    X(Lea4th, "4th Lead", "3ff63b64-3c6c-4d9a-b3ae-0a8c04338402", Gs) \
    X(BigRaw, "Big & Raw", "3a2a4176-a8ac-442a-9d8e-2eb64cab09f0", Gs) \
    X(FatPrk, "Fat & Perky", "1d510b66-ed8f-4d25-bcae-c02cafef2675", Gs) \
    X(JunRav, "JUNO Rave", "8e6f9910-b392-4f4b-8965-4a4b1bb5f20b", Gs) \
    X(JP8BL1, "JP8 Bass Lead 1", "11020ec7-ec61-4e41-ad6c-955711f30f3b", Gs) \
    X(JP8BL2, "JP8 Bass Lead 2", "4265dfce-bd93-4576-bbf3-b7effa034550", Gs) \
    X(SH5BaL, "SH-5 Bass Lead", "56628847-61fc-408e-a707-48a2c8c7a949", Gs) \
    X(DelLea, "Delayed Lead", "92b18cce-1fe9-4e75-9fee-1b5a389af17a", Gs) \
    X(Fanta2, "Fantasia 2", "eafa4f9b-6016-4e20-beea-f80c122597b3", Gs) \
    X(NeAgPa, "New Age Pad", "f35dc97b-2638-46c4-9377-0ac94567d489", Gs) \
    X(BelHea, "Bell Heaven", "6a3afa8a-55d6-4c93-b534-e1a429e0bf37", Gs) \
    X(Fanta3, "Fantasia 3", "292dc812-e058-497e-9607-9b4a083076e0", Gs) \
    X(Fanta4, "Fantasia 4", "54734e27-2008-4b87-ad1b-51c60b9aa73d", Gs) \
    X(AfterD, "After D !", "6637e8b8-8fdb-43dc-a220-26235f199f57", Gs) \
    X(HaP260, "260 Harm Pad", "369b22f2-4a3a-473e-b231-6fb94c2ada6b", Gs) \
    X(ThiMat, "Thick Matrix", "12ec2d91-b0b1-4ccd-94c8-1573975a83b3", Gs) \
    X(HornPd, "Horn Pad", "66e8526f-d0bd-4634-9ee5-8b7452ce87c5", Gs) \
    X(RotStr, "Rotary Strng", "43eb67bc-985c-42de-ace2-84426dbe26ee", Gs) \
    X(OBSoPa, "OB Soft Pad", "d7dbd188-bea9-4a07-b835-a37c67b39c26", Gs) \
    X(SinPad, "Sine Pad", "bb1864db-de39-4884-a51a-1a3b44f348be", Gs) \
    X(OBSoP2, "OB Soft Pad2", "11a6c4fe-66c7-4ad3-aeb4-54b72381717c", Gs) \
    X(OctPad, "Octave Pad", "e33dba9f-4c43-4827-b9ee-0747bd79497f", Gs) \
    X(StaPad, "Stack Pad", "ccb332e9-06ea-4080-afbd-460b26a5c5af", Gs) \
    X(HumPad, "Human Pad", "792d243d-b074-4682-beb6-55381f959c95", Gs) \
    X(SyBrPa, "Sync Brs. Pad", "2dc41fdc-2f10-47c8-98e1-fbb0526584cd", Gs) \
    X(OcPWPa, "Octave PWM Pad", "16c1c16c-4dc0-4788-8398-3a7d8ffbca68", Gs) \
    X(JPSoPa, "JP Soft Pad", "df55b556-79fe-47db-96b4-3f2c5f66cd1e", Gs) \
    X(Pol80s, "80's Polysynth", "83815f63-60ab-4b7c-9b48-2b03a38964f1", Gs) \
    X(Polys2, "Polysynth 2", "806c1ad2-0b12-47e7-b021-cda9b1a216fc", Gs) \
    X(PolKin, "Polysynth King", "ab94ab9f-212d-4f4c-bd09-0e205a3cf09d", Gs) \
    X(SupPol, "Super Polysynth", "5afb6693-d5e6-47ee-9ba0-9b62c86869fc", Gs) \
    X(PowSta, "Power Stack", "e4842a35-742c-42e2-bc49-10578d602ca4", Gs) \
    X(OctSta, "Octave Stack", "28fdd1b9-8c15-4864-bb8f-bc32c938e23c", Gs) \
    X(ResSta, "Resonant Stack", "864efb9f-e83f-4e2a-bb64-4933bd2faaec", Gs) \
    X(TecSta, "Techno Stack", "1b79ccff-086f-49e9-ada5-84878d912b54", Gs) \
    X(PulSta, "Pulse Stack", "0cb2f293-a4ce-4a12-beca-d186690f693f", Gs) \
    X(TwOcRa, "Twin Octave Rave", "0afdc118-a42a-4758-8f1f-a8fafb758bff", Gs) \
    X(OctRav, "Octave Rave", "292e55fc-6146-4a3c-a0f7-145a79a2f951", Gs) \
    X(HapSyn, "Happy Synth", "1f91250c-1c2c-44d2-be8c-83320ad652ef", Gs) \
    X(ForSwe, "Forward Sweep", "456d85e8-69ba-4f50-bd83-a241fc941649", Gs) \
    X(RevSwe, "Reverse Sweep", "9ce6d449-38f6-4690-97b2-1180af54147f", Gs) \
    X(MinRav, "Minor Rave", "a522b142-bdd5-4218-a2e5-2482b774d7be", Gs) \
    X(HeavII, "Heaven II", "03762e69-31cd-477d-8704-671f3948d561", Gs) \
    X(SCHeav, "SC Heaven", "a633be14-219c-47c1-9fc1-2f0ef6310e6c", Gs) \
    X(Itopia, "Itopia", "c44d5b1a-ab4f-4dc4-944f-9ed70727ac54", Gs) \
    X(WatSpa, "Water Space", "0498bd00-273c-40be-beca-b54261094ce2", Gs) \
    X(ColSpa, "Cold Space", "05007287-dbae-4c71-8621-3e903df3a780", Gs) \
    X(NoiPea, "Noise Peaker", "62d6bd68-7c94-4de2-bf6c-216df0de494e", Gs) \
    X(BambHi, "Bamboo Hit", "8bdf8046-d499-42f8-8aa3-0bbdb777c1b8", Gs) \
    X(CosVoi, "Cosmic Voice", "a55966f6-7523-43bf-9e2e-956284743c6d", Gs) \
    X(AuhVox, "Auh Vox", "9cfb29e0-65b6-4a98-9f3a-75f6a945be4f", Gs) \
    X(Auhauh, "AuhAuh", "fea8ffcd-52c2-4a2b-8441-eb9303cfcfb6", Gs) \
    X(Vocord, "Vocorderman", "66c2bbbe-e502-4233-96a4-e6c4cc7603f4", Gs) \
    X(SoBePa, "Soft Bell Pad", "9ee66bd1-003c-4ab2-acf6-45901e343b5e", Gs) \
    X(JP8SqP, "JP8 Square Pad", "149784e1-3a9e-4c86-8d38-abcbe256293b", Gs) \
    X(BePa7t, "7th Bell Pad", "ad4b1b66-0a6a-48d9-a91b-539688f28953", Gs) \
    X(SteGla, "Steel Glass", "4d2b82b8-f4d5-4d12-9034-e104f2216b6d", Gs) \
    X(BotSta, "Bottle Stack", "fbc54c1e-11a7-4b5e-87d2-ba40bd42ebe9", Gs) \
    X(TinPad, "Tine Pad", "8fe45fd4-ac37-4481-bb48-e61418b2f468", Gs) \
    X(PanPad, "Panner Pad", "39bda6d2-b36f-4275-a62c-e6ccc8ffd6c6", Gs) \
    X(StePad, "Steel Pad", "f9773053-ca9b-42a3-b093-3aced2d13116", Gs) \
    X(SpeRav, "Special Rave", "3cdb3fcc-d492-477c-b1c8-9e087a63f9b0", Gs) \
    X(MetPa2, "Metal Pad 2", "39824fec-f2ad-4e62-a08c-230a9cbc5871", Gs) \
    X(VoxPad, "Vox Pad", "338085f9-0638-4717-9d9f-4fd3a87ed76a", Gs) \
    X(VoxSwe, "Vox Sweep", "84a428dd-6e88-47fd-a5ee-fa9e43652955", Gs) \
    X(HorPad, "Horror Pad", "95973f93-9dfc-46b5-aaa7-1b2f0591bec9", Gs) \
    X(SynPad, "SynVox Pad", "5502c624-46e3-4a39-8985-ae04cd9d5f01", Gs) \
    X(SynPa2, "SynVox Pad 2", "e5aa3726-0a65-466f-b527-a254ca83edb9", Gs) \
    X(BreRis, "Breath & Rise", "4245fb83-31f2-45a0-97bb-c5111fce2791", Gs) \
    X(TeaVoi, "Tears Voices", "f1d46753-b69e-4da2-b6de-ad4a43c344d6", Gs) \
    X(PolPad, "Polar Pad", "58addd0f-756f-4637-8dc1-7dab398f4d1f", Gs) \
    X(AmbBPF, "Ambient BPF", "a0d94ea9-e414-4314-8ce5-c0cd6756489d", Gs) \
    X(SyncPa, "Sync Pad", "43975851-4b52-4f59-a419-581786c40b57", Gs) \
    X(Warrio, "Warriors", "1b06999f-02f6-424a-883a-f1ad3c52a14b", Gs) \
    X(Conver, "Converge", "9d52e737-64b1-45b1-9b58-65879d928555", Gs) \
    X(Shwimm, "Shwimmer", "c3484d5f-293f-4bea-8ec7-ffb31787227d", Gs) \
    X(CelPad, "Celestial Pad", "8e9cabe5-b35a-4ab3-bf2b-36a95b63d9b6", Gs) \
    X(BagSwe, "Bag Sweep", "131d6a18-3d6a-4d24-841f-900ddee472c4", Gs) \
    X(SwePip, "Sweep Pipe", "f71c2fa1-e150-41e2-a35c-d17c99e26e17", Gs) \
    X(SweSta, "Sweep Stack", "be79a3d3-c9f0-4793-a48f-e13f9205aa29", Gs) \
    X(DeeSwe, "Deep Sweep", "d52f6afa-5410-4e87-97c5-0131d12d73ea", Gs) \
    X(StrPad, "Stray Pad", "64830695-5dd9-48eb-841c-2a30821df1dc", Gs) \
    X(HarRai, "Harmo Rain", "dc88b2f9-7352-4921-9dbe-24056d488a78", Gs) \
    X(AfrWoo, "African wood", "6786076c-b6fc-4df8-bccc-bb2a49ce461c", Gs) \
    X(AnkPad, "Anklung Pad", "6582902b-11c0-453c-821b-c54659b7516f", Gs) \
    X(RatPad, "Rattle Pad", "a370b899-37a4-43e6-acea-e455c1555579", Gs) \
    X(SawImp, "Saw Impulse", "6e56d76b-2d97-4a2a-8240-5757fbabad49", Gs) \
    X(StraSt, "Strange Str.", "0e57b25a-a1c8-4c9e-ac63-85790a4bf7c6", Gs) \
    X(FasPad, "FastFWD Pad", "e26753d7-8551-4cc4-a736-a2c9b2845b7f", Gs) \
    X(ClaPad, "Clavi Pad", "79130f00-912c-485b-bdff-07ec259d5b57", Gs) \
    X(EPPad, "EP Pad", "fd6d8e25-b8ed-499f-934d-56bc0a5ce9b7", Gs) \
    X(TamPad, "Tambra Pad", "3580b802-4d8f-402f-a495-c4654b9b4bce", Gs) \
    X(CPPad, "CP Pad", "8d905a1d-aea5-4e76-8ed1-337e9745f3da", Gs) \
    X(Ancest, "Ancestral", "819bd2b7-0ded-48a5-bef9-e85c02b49d13", Gs) \
    X(Prolog, "Prologue", "abf43ef7-f958-4027-befa-e98c9f5663b0", Gs) \
    X(Prolo2, "Prologue 2", "c789e55c-f20c-424a-ab81-b03f0f1e593e", Gs) \
    X(HolStr, "Hols Strings", "bc1de0c4-7b0e-4168-9f04-f91ce296185d", Gs) \
    X(HisWav, "History Wave", "143c063a-0d64-4d0e-8c28-cafdce4933ee", Gs) \
    X(Rave, "Rave", "ad470453-c0fe-4281-b3e6-972f041933d5", Gs) \
    X(SynMal, "Synth Mallet", "a8e2c5c8-dc68-4b25-8dca-bf286de7d5f0", Gs) \
    X(SofCry, "Soft Crystal", "23ec5ce2-7cb3-42fa-91b7-ba8226555de8", Gs) \
    X(RouGlo, "Round Glock", "cbb94e3f-0432-4719-9ae6-824751154ca0", Gs) \
    X(LouGlo, "Loud Glock", "9e58a0ec-9e55-4e7e-bd53-5de33af3ff3b", Gs) \
    X(GloChi, "Glocken Chime", "03acecc6-de5b-4c13-ae70-db99dfe748e1", Gs) \
    X(CleBel, "Clear Bells", "52e31f02-4abe-4e06-84f0-be56aebba99c", Gs) \
    X(ChrBel, "Christmas Bells", "c489bf6b-9b67-483d-b3cd-1753843df19a", Gs) \
    X(VibBel, "Vibra Bells", "99963f20-5063-49d5-b5cc-738c8c43e6a5", Gs) \
    X(DigBel, "Digi Bells", "4966a7b5-37b9-4a17-8ac1-4571d69691e9", Gs) \
    X(MusBel, "Music Bells", "49303b99-986d-4af2-abad-114cf7ce90e8", Gs) \
    X(AnaBel, "Analog Bells", "7eb03dad-2834-48f4-a155-7171b2e8a342", Gs) \
    X(BloBel, "Blow Bells", "cf7c604d-d170-41fd-bcc3-a4134ea9deb8", Gs) \
    X(HypBel, "Hyper Bells", "283dbe67-c844-446d-bd49-9397854bea05", Gs) \
    X(ChoBel, "Choral Bells", "9c2c9a77-f86c-4fea-861e-8e352adba2f6", Gs) \
    X(AirBel, "Air Bells", "d46af3ee-0a4b-4430-8a44-d068a0e6510e", Gs) \
    X(BelHrp, "Bell Harp", "45ade68e-a0c3-4339-9d1a-117627eaabbd", Gs) \
    X(Gameli, "Gamelimba", "f948a32b-9b28-4fe4-bb7d-87af54bbcae4", Gs) \
    X(JunBel, "JUNO Bells", "239786d9-ffff-43d8-99e6-74f28719ad52", Gs) \
    X(JPBell, "JP Bells", "c3f946ea-e4e3-468c-97d3-69f2b54e1065", Gs) \
    X(PizBel, "Pizz Bells", "8d23c06d-c5a8-4a5f-9032-6316a25731e2", Gs) \
    X(BotBel, "Bottom Bells", "90ee7a48-bd67-4fc8-b9d0-80a2af2c6567", Gs) \
    X(WarAtm, "Warm Atmosphere", "0f98e7df-7ddf-4406-b6ea-7d57f3b9416f", Gs) \
    X(NylHrp, "Nylon Harp", "1a58b150-868a-4875-aa09-a0214edbf443", Gs) \
    X(Harpvo, "Harpvox", "3def0235-ad30-4e3c-a1fd-faa60236ec64", Gs) \
    X(HolRel, "Hollow Releas", "208a1b26-35c2-4b4d-b5cd-523193429c42", Gs) \
    X(NylRho, "Nylon + Rhodes", "f20eedc4-f13c-4a00-a584-6deabee5a73c", Gs) \
    X(AmbPad, "Ambient Pad", "7222a8d6-7027-4bf0-a4cb-e3e6dd795992", Gs) \
    X(Invisi, "Invisible", "f66a127d-f998-40e7-948a-892cc8d1046e", Gs) \
    X(PulKey, "Pulsey Key", "c7306c90-2276-4823-a8cf-1f026fdc3735", Gs) \
    X(NoiPia, "Noise Piano", "a4223ec3-e71c-43bd-96ce-5dc140c20af9", Gs) \
    X(HeaAtm, "Heaven Atmosphere", "9cf7728d-b67c-41cd-a8d2-ef2a5d6eaf88", Gs) \
    X(TamAtm, "Tambra Atmosphere", "3b3b8ba8-e838-4f70-8bd1-ec79c7b7f010", Gs) \
    X(ShiSta, "Shining Star", "11c87382-9241-44a9-aad7-883c466a16f3", Gs) \
    X(OBStab, "OB Stab", "1ff3705c-6fad-4c42-954e-70758428e1e3", Gs) \
    X(BraSta, "Brass Star", "ca5d1d52-fb62-41a1-8d31-567ac80dfbd4", Gs) \
    X(ChoSta, "Choir Stab", "339090a7-ea38-42f7-8428-0364443ea30a", Gs) \
    X(D50Ret, "D-50 Retour", "17c2d164-50a8-4a57-9639-0c6356585fae", Gs) \
    X(SouWin, "Southern Wind", "fb08bff3-8102-4a98-916e-1b7d07387d88", Gs) \
    X(SymBel, "Symbolic Bell", "449306c1-568d-469e-995e-5b5f782f703c", Gs) \
    X(OrgBel, "Org Bell", "425555b9-c049-4928-ab7d-d3d2992121de", Gs) \
    X(Goblin, "Goblinson", "dd298373-2b53-4cc3-878b-e54b4ac07930", Gs) \
    X(ScFi50, "50's Sci-Fi", "483b5476-0970-4cf0-a7ad-2fb604fe59ed", Gs) \
    X(Abduct, "Abduction", "6f0469b4-ece8-4876-85b9-0448adbc7f66", Gs) \
    X(Auhbie, "Auhbient", "799b8186-11bd-44cf-af87-453823efc14d", Gs) \
    X(LFOPad, "LFO Pad", "d8eb2c27-5271-47e8-934c-566c7789a8fd", Gs) \
    X(RanStr, "Random Str", "fb4114b9-3ec2-44af-9499-4b816100f285", Gs) \
    X(RanPad, "Random Pad", "b9c2cb10-a0c3-4905-9fbd-8c37ec0bb976", Gs) \
    X(LoBiPa, "Low Birds Pad", "79bf5352-70fc-4dfa-8872-62ff331941df", Gs) \
    X(FalDow, "Falling Down", "7a09bd4b-0891-45b2-8bd1-52d8173c5661", Gs) \
    X(LFORav, "LFO RAVE", "b9d8e268-3b24-4bcf-acb5-84367c695d0b", Gs) \
    X(LFOHor, "LFO Horror", "1212ed19-de76-4432-b237-8b38713b6b4c", Gs) \
    X(LFOTec, "LFO Techno", "5b7ccf45-79e2-4156-ae8f-d3569cf11446", Gs) \
    X(Altern, "Alternative", "c2706234-ecf3-4791-9839-6d76bc6103fe", Gs) \
    X(UFOFX, "UFO FX", "c88d4c58-32cf-44e3-8c27-bd9839ff3c14", Gs) \
    X(GarMan, "Gargle Man", "e990a82c-a81a-47b5-80b6-0b92aa60ac11", Gs) \
    X(SweeFX, "Sweep FX", "a0ce6e05-a5ee-4b60-bd00-60bcb576aba7", Gs) \
    X(LMHaCo, "LM Has Come", "4a6c6760-8d89-4825-9a27-4413fcaff7d9", Gs) \
    X(FalIns, "Fallin Insect", "30ebd71d-1de5-411d-956d-f7df12ec1da0", Gs) \
    X(LFOOct, "LFO OctaveRave", "6c9f419c-9376-4898-b5c8-55a2f962047c", Gs) \
    X(JusBef, "Just Before", "74b2fb1d-a0ff-4095-af56-eda9c6a381d1", Gs) \
    X(RNFlCh, "RND Fl. Chord", "47a6b305-ad0a-4f37-89bc-a53fc3b337d3", Gs) \
    X(RanEnd, "Random Ending", "ddd4a3a0-2d6c-463d-9c82-92561908e9fc", Gs) \
    X(RanSin, "Random Sine", "a27d23f7-3f8b-4e0c-87ae-af46d2a99676", Gs) \
    X(EatFil, "Eating Filter", "46b9f370-eb4f-48f9-8887-8de5bcb4e2d2", Gs) \
    X(NoSaHi, "Noise & Saw Hit", "b420211e-c149-45b5-bbb3-e1b1fb8f53ae", Gs) \
    X(PouMag, "Pour Magic", "cbd262cb-3bc2-47b7-8a7d-effeacdd7690", Gs) \
    X(DanDri, "Dancing Drill", "eeb5fe8d-367f-49a8-bc3a-0e8225a50762", Gs) \
    X(DirSta, "Dirty Stack", "f9159fae-0353-4f41-a9ef-0eb7f6eb10b4", Gs) \
    X(BigBlu, "Big Blue", "0726a888-5f3c-4f67-aa8a-bc0574fcb6ee", Gs) \
    X(StatHi, "Static Hit", "9958109a-41fa-4496-8e24-9dd9afc618ca", Gs) \
    X(AtMoFX, "Atl. Mod. FX", "47f9ff68-2a6e-4bdb-bdd3-754b0c73254c", Gs) \
    X(AciCop, "Acid Copter", "fe9371ed-7e68-424f-97c8-f58e7bbc7810", Gs) \
    X(EchBel, "Echo Bell", "aeed2a94-d03e-48f0-9d62-4e8100680de8", Gs) \
    X(EchPan, "Echo Pan", "5fadb645-45f0-4695-93d2-5a0cf7c395f3", Gs) \
    X(EchPa2, "Echo Pan 2", "ebaefb50-8990-4380-8c01-cb661b60ef1e", Gs) \
    X(BigPan, "Big Panner", "aba4acfb-30a3-4bd9-97a6-0a9d13dbb2cb", Gs) \
    X(ResPan, "Resonant Panner", "a68f25e7-50ad-4992-956d-58c1de0f5bc7", Gs) \
    X(WatPia, "Water Piano", "aa395144-8ea4-4ff4-854d-600dabb819c3", Gs) \
    X(EchSyn, "Echo SynBass", "0af3a8c8-cc47-4f94-a1bc-9a9edbfe5671", Gs) \
    X(PanSeq, "Pan Sequence", "06b2f464-06de-4d1b-a049-e4605b9cfdb9", Gs) \
    X(Aqua, "Aqua", "b58b47a0-555d-4e7a-8ca3-b6ca175a557c", Gs) \
    X(PanLea, "Panning Lead", "94f20111-fd0a-4af7-a052-1c90d1f8bebe", Gs) \
    X(PanBra, "Panning Brass", "f3d49aad-f220-4efc-ae35-9a1bd47190a7", Gs) \
    X(StaTh2, "Star Theme 2", "1871dd69-e0a9-4f6b-81a4-dff919a91f30", Gs) \
    X(StaMin, "Star Mind", "01576674-c70c-418c-a329-65f116909dc0", Gs) \
    X(StaDus, "Star Dust", "2ca6ad2a-0946-4614-ba45-a7ea7572d8d5", Gs) \
    X(RepTra, "Rep. Trance", "a1e9d916-a85f-4e75-a97f-829a1edb332e", Gs) \
    X(Ethera, "Etherality", "aadf9e95-6140-4f47-94a7-9fd90b8a6363", Gs) \
    X(MysPad, "Mystic Pad", "24eeec5f-870c-44e8-b971-5d4440d1e199", Gs) \
    X(DrePad, "Dream Pad", "5d59cf8e-a588-4d92-aadd-5975c97f629b", Gs) \
    X(SilPad, "Silky Pad", "6e00b1f9-1cf6-4411-bb09-3297da998be4", Gs) \
    X(DrePa2, "Dream Pad 2", "de726f2a-eb5e-49b4-bee8-143d1e80793a", Gs) \
    X(SilPa2, "Silky Pad 2", "ba16f54a-8203-4b96-aa76-696b24ec72ba", Gs) \
    X(NewCen, "New Century", "8e4d8698-e0bd-4250-a2b8-689e33efe54b", Gs) \
    X(Atm7th, "7th Atmosphere", "a8023a72-33c6-445f-a9b6-4bbf71b11c75", Gs) \
    X(GalWay, "Galaxy Way", "ea7774de-b627-4ac2-bb4e-c930214280a1", Gs) \
    X(RisOsc, "Rising Oscillator", "5c73e52a-9102-41e4-80fb-2e26db0229cb", Gs) \
    X(Sitar2, "Sitar 2", "2fcfdbb5-898d-4fda-abc7-9f2cb991126b", Gs) \
    X(DetSit, "Detune Sitar", "566a14f7-f242-494b-a2df-7854d69521d8", Gs) \
    X(Sitar3, "Sitar 3", "fc8783c5-f131-4db9-8434-5cb5d0cb5f2d", Gs) \
    X(SitDro, "Sitar/Drone", "581c1397-232f-4ebc-a5ee-516671bb9018", Gs) \
    X(Sitar4, "Sitar 4", "2f50bc29-2132-4ff1-991d-81cd581cc4cd", Gs) \
    X(Tambra, "Tambra", "27f879bb-4d4b-4bb3-b6d9-a207644c9cb8", Gs) \
    X(Tambur, "Tamboura", "0a3e7ec2-85b3-4ff0-ae33-3458afb0a6b8", Gs) \
    X(MutBan, "Muted Banjo", "5791680b-347f-45c4-b379-35bef039096d", Gs) \
    X(Rabab, "Rabab", "dffb41ea-17ff-4b18-a480-7ddf7c69374b", Gs) \
    X(SanXia, "San Xian", "adce97a4-a04f-4c3b-a562-c3926b8a1cff", Gs) \
    X(Gopich, "Gopichant", "8b786971-20b5-40d8-bb2b-b0cd5522b849", Gs) \
    X(Oud, "Oud", "6aab0e55-a4c4-4999-82b1-e7a9ef11bb00", Gs) \
    X(OudStr, "Oud + Strings", "5cab4cf3-5b91-4df7-b88d-11114f9ec7ae", Gs) \
    X(PiPa, "Pi Pa", "0deedcc8-980d-4efe-a6f7-0122480b8d08", Gs) \
    X(Tsugar, "Tsugaru", "6472dd42-abfb-44a3-b5de-3e169038bca2", Gs) \
    X(SynSha, "Synth Shamisen", "ac409503-55ba-4965-b625-47e61bc6f899", Gs) \
    X(GuZhen, "Gu Zheng", "9d9ae1c2-698b-4a28-96bf-249e80a1b902", Gs) \
    A(TaiKot, "Taisho Koto", Gs) \
    X(Kanoon, "Kanoon", "c64e0203-c4f6-4518-aa8d-847cd9d028e9", Gs) \
    X(KanCho, "Kanoon + Choir", "e85f6932-1464-468c-9b44-f50ba4d54164", Gs) \
    X(OctHrp, "Octave Harp", "4277138a-978e-403f-ac34-e6c9b613f032", Gs) \
    X(Sanza, "Sanza", "276b6e83-53f2-4489-baa7-86d6d93910cc", Gs) \
    X(Bodhra, "Bodhran", "d9e1f632-6f2d-4039-8a96-f77fe98c8430", Gs) \
    X(BodMut, "Bodhran Mute", "c37db75f-953d-47bf-80c9-a2c240403e08", Gs) \
    X(Didger, "Didgeridoo", "6485f5b6-3fe2-4062-a2cd-27785fc57f7e", Gs) \
    X(UilPip, "Uilleann Pipe", "7719b30a-49be-47b7-a6a0-4dc9e6dca85f", Gs) \
    X(UiPiNm, "Uilleann Pipe Nm", "f5b3e8ed-4306-4d79-ab79-12b2830ccf8b", Gs) \
    X(UiPiOr, "Uilleann Pipe Or", "fda8b7d9-00d9-4d8d-8120-a88f2d1da21f", Gs) \
    X(ErHu, "Er Hu", "6d96d410-9cdb-4bcf-b09d-da6fb973c894", Gs) \
    X(GaoHu, "Gao Hu", "c23d9d3a-55e9-4c7d-a1e8-70c07c8174c6", Gs) \
    X(Shana2, "Shanai 2", "591718db-276c-4fc7-99fe-3e3a19432c29", Gs) \
    X(Pungi, "Pungi", "50834cd0-1f0c-4e92-a165-8584fb1d9000", Gs) \
    X(Hichir, "Hichiriki", "f375042a-725f-496d-884c-d3cbabb15d28", Gs) \
    X(Mizmar, "Mizmar", "f25b4205-0dfd-4c12-bcff-6e2335edec18", Gs) \
    X(Suona, "Suona", "6069c31a-1e9b-4e17-82a7-fe8428c1f79e", Gs) \
    X(Suona2, "Suona 2", "4d0e05d5-7029-45fb-acbe-3bbd42821222", Gs) \
    X(Bonang, "Bonang", "345149f7-1c9f-41fa-9ec4-9b4717f1eae9", Gs) \
    X(Gender, "Gender", "9e0049c3-c757-4f00-b92c-89a34cdfbdc2", Gs) \
    X(GamGon, "Gamelan Gong", "28521802-c6de-41a4-911f-d7aee8e26db0", Gs) \
    X(SynGam, "Synth Gamelan", "a09a5f42-fc0b-410c-8a15-770657ce68f5", Gs) \
    X(JangGu, "Jang Gu", "62fc8c2b-8ead-4694-83be-77e7a79410e6", Gs) \
    X(Jegoga, "Jegogan", "0a6c9981-57db-4c9e-a48e-fbdab9d01210", Gs) \
    X(Jublag, "Jublag", "328b0201-5465-4a97-ad38-bde7948aa6b1", Gs) \
    X(Pemade, "Pemade", "233979b1-d50b-4be5-bb21-abf14f352024", Gs) \
    X(RamaCy, "RAMA Cymbal", "1f740358-7843-4ed1-91e3-90eccdb78662", Gs) \
    X(Kajar, "Kajar", "2ac6af85-43ea-44c3-8186-a7e99b01196e", Gs) \
    X(Kelont, "Kelontuk", "bdbf6045-54b0-4b2c-a284-53365be30d53", Gs) \
    X(KeloMt, "Kelontuk Mt", "6fb716f2-db59-4647-a1aa-593e2a4049d0", Gs) \
    X(KelSid, "Kelontuk Sid", "307b2546-34cb-45b2-9f04-1c3a75fcc9cd", Gs) \
    X(KopyOp, "Kopyak Op", "8649e2df-de79-469f-bd22-7e22197508ae", Gs) \
    X(KopyMt, "Kopyak Mt", "4f05492a-e84d-448b-8c4e-3c3a9f51de88", Gs) \
    X(CenCen, "Ceng Ceng", "60e6d0e1-3446-41a2-a1a0-64a20231d741", Gs) \
    X(Reyoun, "Reyoung", "63a27a91-bb08-493b-80cd-2e30a33dc2c5", Gs) \
    X(Kempur, "Kempur", "43128250-17d3-4d42-b896-a5f9d5f4cc6a", Gs) \
    X(JunCra, "Jungle Crash", "97ce36f3-9804-4f1c-a93f-342d6e684e18", Gs) \
    X(CraMen, "Crash Menu", "109b8cc0-3a66-4b39-a339-590280f31324", Gs) \
    X(RiCyMe, "Ride Cymbal Menu", "de75e0bb-8dee-478b-b10d-957b77818967", Gs) \
    X(RiBeMe, "Ride Bell Menu", "5185e5fb-4c8c-455c-9fa5-c6b7d7a28ad3", Gs) \
    X(Atarig, "Atarigane", "6452d69c-dd60-415f-8934-00c0c14d1d67", Gs) \
    X(Tambou, "Tambourine", "432034ab-f6c8-47e1-84a7-0c6fe6f628d6", Gs) \
    X(IslMlt, "Island Mlt", "b28985a7-a6ad-44d0-828b-4a175edec79e", Gs) \
    A(Castan, "Castanets", Gs) \
    X(Angklu, "Angklung", "f5d3392e-79eb-4847-83fb-44b326945660", Gs) \
    X(AngRhy, "Angklung Rhythm", "d0d50204-a7f8-4b7f-909b-8ef677627498", Gs) \
    X(FinSna, "Finger Snaps", "8b7f723d-b9dc-4d58-b596-46f2f93d5997", Gs) \
    X(HaC909, "909 Hand Clap", "a1d2b171-68f8-460e-952b-060d7b8a4031", Gs) \
    X(HaClMe, "Hand Clap Menu", "a74a6389-9ac3-42a0-8b48-b62849703d39", Gs) \
    X(SmaTai, "Small Taiko", "c34c751b-c640-434b-9706-eb4b66d855ca", Gs) \
    A(ConBD, "Concert Bass Drum", Gs) \
    X(CoBaDM, "Concert Bass Drum Mt", "adc665d1-6754-432a-a11d-31fd703f9bdd", Gs) \
    X(JuBaDr, "Jungle Bass Drum", "8573ce45-dae7-438d-907e-4b1d5bc251cc", Gs) \
    X(TeBaDr, "Techno Bass Drum", "f276239a-a04d-4321-8d30-c8cdfcb0b118", Gs) \
    X(Bounce, "Bounce", "13455730-8a4b-4759-8aee-293ccb41d1d0", Gs) \
    X(KenWad, "Kendang Wadon", "a7fcfb92-63fc-4cb2-b2a2-3972e04f9779", Gs) \
    X(Bebaro, "Bebarongan", "5db1ce5f-c815-474d-80cc-6d1ad98cbd26", Gs) \
    X(Pelego, "Pelegongan", "544618c6-6d6a-40f2-ae70-1f7d803d9994", Gs) \
    X(Dhola1, "Dholak 1", "39e267d3-35fe-42b6-b177-4205aeadded6", Gs) \
    X(Dhola2, "Dholak 2", "13932b22-a133-4a2a-a2c7-de4114443a52", Gs) \
    X(JuBaDR, "Jungle Bass Drum Roll", "7590632f-c622-48a3-97b3-524b3dc3904f", Gs) \
    X(KicMe1, "Kick Menu 1", "97e1f6f0-a559-4b3c-88bc-8bfc4147be57", Gs) \
    X(KicMe2, "Kick Menu 2", "c783d9fb-f5c9-4a4c-81d5-95163b782d53", Gs) \
    X(KicMe3, "Kick Menu 3", "88b2fd02-057f-45e2-a87d-582da7028541", Gs) \
    X(KicMe4, "Kick Menu 4", "c54249f6-e88c-4f9f-9a21-487bef87baaf", Gs) \
    X(ReaTom, "Real Tom", "6be924de-5922-497a-b730-ce55e34108b8", Gs) \
    X(ReaTo2, "Real Tom 2", "24cc4f88-78bc-42e5-9a9d-b11572d04b7b", Gs) \
    X(JazTom, "Jazz Tom", "4a9916ef-3f07-4991-aa92-4196d0664a60", Gs) \
    X(BruTom, "Brush Tom", "86884179-7daa-4cce-804d-432630e8dc07", Gs) \
    X(MelTo2, "Melodic Tom 2", "4a847620-5143-4c5c-8a2f-05a4b5e206c1", Gs) \
    X(RocTom, "Rock Tom", "9e3918a8-759f-4b6b-b9fb-9731232073bc", Gs) \
    X(RaSnDr, "Rash Snare Drum", "459bf7de-07f2-47dd-9517-f990d0225824", Gs) \
    X(HoSnDr, "House Snare Drum", "dd3f1324-7de2-4fae-a7e9-9f94e9f51aef", Gs) \
    X(JuSnDr, "Jungle Snare Drum", "56bbda60-4011-4d80-a654-d85f33889826", Gs) \
    X(SnD909, "909 Snare Drum", "58dceb31-45b3-4762-bc39-5ff111abffee", Gs) \
    X(JuSnDR, "Jungle Snare Drum Roll", "0020fec6-2193-405c-addd-38eb48bd95cb", Gs) \
    X(SnDrM1, "Snare Drum Menu 1", "9fecae8e-b024-4350-9936-0808cfc2468b", Gs) \
    X(SnDrM2, "Snare Drum Menu 2", "04b8a2f5-f7b4-455c-ae02-371797dd4b26", Gs) \
    X(SnDrM3, "Snare Drum Menu 3", "12755c00-abba-4ab4-8c3f-b4c4a173e1ed", Gs) \
    X(SnDrM4, "Snare Drum Menu 4", "c836a191-cece-4fff-88c9-ed33ec370301", Gs) \
    X(SnDrM5, "Snare Drum Menu 5", "266fb1b1-0e0b-404e-8e04-881df1b79f8a", Gs) \
    X(Tom808, "808 Tom", "3739366e-75b8-4b6a-b912-63b0d2c91866", Gs) \
    X(ElePer, "Elec Perc", "0e3abe06-274e-4254-b722-247a4bc9f5ca", Gs) \
    X(SinPer, "Sine Percussion", "23761d54-f201-4a14-8aba-d770c41218f6", Gs) \
    X(Tom606, "606 Tom", "9b3305f5-405b-4dc2-b642-b2d8fc67a1f1", Gs) \
    X(Tom909, "909 Tom", "b7425b5a-5e79-4daa-b4f3-a4850416d3ae", Gs) \
    X(DiT606, "606 Distortion Tom", "3e236615-a1d6-46a2-a435-a3f511c281bc", Gs) \
    X(RevCy2, "Reverse Cymbal 2", "882b2dbb-9616-426c-ae05-b77d645a13b8", Gs) \
    X(RevCy3, "Reverse Cymbal 3", "6e69808b-622d-430e-8a7e-d1b2388d3920", Gs) \
    X(RevCy4, "Reverse Cymbal 4", "2e776d10-792d-4088-b919-eb11751777b1", Gs) \
    X(RevSn1, "Reverse Snare 1", "a1d417ad-706c-4d17-a0a7-6041bcd9e553", Gs) \
    X(RevSn2, "Reverse Snare 2", "cb78cf04-f978-424f-b1b4-6503f917f3e3", Gs) \
    X(RevKi1, "Reverse Kick 1", "5e470de3-ce4a-4855-9779-3c0e14576f96", Gs) \
    X(ReCoBD, "Reverse Con Bass Drum", "45963559-1c60-4af5-a8ce-ebea48fc6fa2", Gs) \
    X(RevTo1, "Reverse Tom 1", "cadd34fe-0071-4dd5-8283-b9d5927a2a55", Gs) \
    X(RevTo2, "Reverse Tom 2", "750bdd48-53be-4e03-84e1-1cf92e190d0b", Gs) \
    X(RevTo3, "Reverse Tom 3", "93f8a47f-f1e3-479c-9fcb-13ce5a7e9303", Gs) \
    X(RevTo4, "Reverse Tom 4", "a5c070ac-bd9f-40a9-ac76-991d833311a2", Gs) \
    X(ReSDM1, "Reverse Snare Drum Menu1", "8bb35948-35d3-4a8f-a9e4-45b1335eaf10", Gs) \
    X(ReSDM2, "Reverse Snare Drum Menu2", "4b5d60a6-538c-4e5d-b33d-ae74685c2baf", Gs) \
    X(ReSDM3, "Reverse Snare Drum Menu3", "d670d436-3f74-4e76-8f58-d63ad9fd78ab", Gs) \
    X(ReBDM1, "Reverse Bass Drum Menu1", "ac22ca92-1852-4523-897e-f90018dea486", Gs) \
    X(ReBDM2, "Reverse Bass Drum Menu2", "c9d4019d-e87e-4379-85a5-e37eb3e4d3b6", Gs) \
    X(ReBDM3, "Reverse Bass Drum Menu3", "fcdf0557-d679-4e53-921b-4af34a6a83d3", Gs) \
    X(ReClMe, "Reverse Clap Menu", "141dad7b-f15a-4ebe-b5a5-cb535a780f29", Gs) \
    X(GuiCuN, "Guitar Cut Noise", "bf643368-f566-4140-b658-986f68ec8a8a", Gs) \
    X(StrSla, "String Slap", "451911a0-3b7c-4e69-9d3f-cdb8e7a2bbf2", Gs) \
    X(GuCuN2, "Guitar Cut Noise 2", "838333e6-f6d8-426b-bd0c-6b54efcff747", Gs) \
    X(DiCuNo, "Distortion Cut Noise", "87421400-b170-433a-bc00-4c0f86ea5dd2", Gs) \
    X(BasSli, "Bass Slide", "accb499f-17a5-4791-bf52-738297340084", Gs) \
    X(PicScr, "Pick Scrape", "11f998bf-f12e-4eb7-8857-d7ea7ff9212f", Gs) \
    X(GuFXMe, "Guitar FX Menu", "d9bc2876-49cd-4b69-81e3-0ef556a048b9", Gs) \
    X(BarPiz, "Bartok Pizzicato", "7cb3bffa-e8f9-49e9-8234-ac64d157a2fc", Gs) \
    X(GuiSla, "Guitar Slap", "f4df270a-3f44-4d36-a90e-4311ebcb70a9", Gs) \
    X(ChorSt, "Chord Stroke", "7a8a53b5-0665-469c-93f7-87043843f6c5", Gs) \
    X(BiwStr, "Biwa Stroke", "71ce12d8-f65d-4047-b6e2-ea5c2de47db7", Gs) \
    X(BiwTre, "Biwa Tremolo", "9beac13d-b8e8-4b6f-a8f6-4ad7c361d5f6", Gs) \
    X(AcBaNM, "Acoustic Bass Noise Menu", "5048826a-777b-4756-9cc0-2bf808900583", Gs) \
    X(DiGuNM, "Distortion Guitar Noise Menu", "9c31ae1e-af76-4123-8e54-b7f06aa8d2ce", Gs) \
    X(ElGNM1, "Electric Guitar Noise Menu 1", "06ed6ec2-9843-42a0-9328-475231e34df4", Gs) \
    X(ElGNM2, "Electric Guitar Noise Menu 2", "8871a73d-f4b3-4973-99f2-76e598fb82e0", Gs) \
    X(GuStMe, "Guitar Stroke Menu", "2683f985-84f7-4d2e-b82e-26f7611f6924", Gs) \
    X(GuSlMe, "Guitar Slide Menu", "cf76eb5e-2433-4772-9b3e-c145dc4c11ff", Gs) \
    X(AcBaMN, "Acoustic Bass Mute Noise", "ac0c62ab-ae9b-4bff-b7f1-7e81e426c1f8", Gs) \
    X(AcBaTN, "Acoustic Bass Touch Noise", "fc37ec55-7d83-401c-aa06-122fcfbbe52a", Gs) \
    X(AcBaAN, "Acoustic Bass Atack Noise", "02d94ed4-dc49-412f-afbb-854d4414863e", Gs) \
    X(TeUpNo, "Telecaster Up Noise", "77c37c9c-23cd-455d-9e31-1c2e1230c64c", Gs) \
    X(TeDoMN, "Telecaster Down Muted Noise", "30320255-62de-4285-ad6f-45b7bee49ae8", Gs) \
    X(TeUpMN, "Telecaster Up Muted Noise", "c0351f47-7f67-4f4f-a14f-4d0e9cdad909", Gs) \
    X(TeDoNo, "Telecaster Down Noise", "a24a84fa-66e3-44d4-a376-4500a1679029", Gs) \
    X(DiGuUN, "Distortion Guitar Up Noise", "bca65097-7c93-41b7-b301-c7c8f1b6beb0", Gs) \
    X(DiGDN1, "Distortion Guitar Down Noise 1", "dc86820b-89de-44c9-8a86-4d8e470432e4", Gs) \
    X(DiGDN2, "Distortion Guitar Down Noise 2", "c21cf065-ea14-4b50-8552-d7305bf6e887", Gs) \
    X(DiGuMN, "Distortion Guitar Mute Noise", "dd44c376-78b4-4376-9ae1-ec69402eac64", Gs) \
    X(GuStN5, "Guitar Stroke Noise 5", "0eee28f4-b0d7-45ee-bfff-6ac2468836e8", Gs) \
    X(StGSN1, "Steel Guitar Slide Noise 1", "807230fc-ee66-4fce-87ba-745c5ae038f5", Gs) \
    X(StGSN2, "Steel Guitar Slide Noise 2", "26815ff4-d4fa-43ee-b6b3-f50c3c7a60e4", Gs) \
    X(StGSN3, "Steel Guitar Slide Noise 3", "155e8471-efa6-45a8-958e-d5dc30b9bd8e", Gs) \
    X(StGSN4, "Steel Guitar Slide Noise 4", "43b85221-efb6-4122-8a17-4b0912f1a5e6", Gs) \
    X(GuStN1, "Guitar Stroke Noise 1", "136f4376-aca1-4bbe-a213-c621eb766d04", Gs) \
    X(GuStN2, "Guitar Stroke Noise 2", "f574c6a1-712f-4564-b1d3-9a9736ba8b2a", Gs) \
    X(GuStN3, "Guitar Stroke Noise 3", "c052b47b-2c15-44ce-9bb5-128f23350a5f", Gs) \
    X(GuStN4, "Guitar Stroke Noise 4", "75eda7d0-658d-4b41-878c-76edd5a88948", Gs) \
    A(FlKyCl, "Flute Key Click", Gs) \
    X(BrNoMe, "Breath Noise Menu", "fc4f9ee0-6abd-4121-90e6-7e20d23863e4", Gs) \
    X(FluBr1, "Flute Breath 1", "f58fcd80-6d52-4ee1-8ce4-63f7b57cf0bc", Gs) \
    X(FluBr2, "Flute Breath 2", "160b027a-292d-4049-b70e-8aeb7ce4e858", Gs) \
    X(FluBr3, "Flute Breath 3", "c0004990-1f9e-464a-a002-c685ce3313b1", Gs) \
    X(VoxBr1, "Vox Breath 1", "769371e0-69fd-491c-bdfd-5dcb0d5272ef", Gs) \
    X(VoxBr2, "Vox Breath 2", "3025ed69-0f41-4f5c-a619-1d3dc6e4c9c6", Gs) \
    X(TroNoi, "Trombone Noise", "ebc1cf54-8f58-494f-857c-5ececc65e5b7", Gs) \
    X(TrumNo, "Trumpet Noise", "b423a8c5-5443-43c3-bec3-d5e46ac1ee98", Gs) \
    A(Rain, "Rain", Gs) \
    A(Thunde, "Thunder", Gs) \
    A(Wind, "Wind", Gs) \
    A(Stream, "Stream", Gs) \
    A(Bubble, "Bubble", Gs) \
    X(Wind2, "Wind 2", "655a90c3-3606-41c3-8db3-d97880634e37", Gs) \
    X(Cricke, "Cricket", "98c3210e-a2b9-4def-93d0-24bf268af76e", Gs) \
    X(PinNoi, "Pink Noise", "4f27d970-f99f-440f-8086-6ec461756d46", Gs) \
    X(WhiNoi, "White Noise", "6dc51750-aae5-4ab5-b519-1c757211d611", Gs) \
    A(Dog, "Dog", Gs) \
    X(HorsGa, "Horse-Gallop", "4f8d3a2e-6ac6-443e-ade3-e7e26a02b10a", Gs) \
    X(Bird2, "Bird 2", "86dee2d8-de1f-4fcb-b614-a803944501cb", Gs) \
    X(Kitty, "Kitty", "6fae5911-5247-42f2-bd62-1eda0f2ccb76", Gs) \
    X(Growl, "Growl", "ac7ed922-58e6-492e-9cd6-b3f700e7a5bb", Gs) \
    X(Growl2, "Growl 2", "1fad60d3-fbc5-4c61-a1b6-5542c7545ac1", Gs) \
    X(FanAni, "Fancy Animal", "bcf17cfb-deb2-4169-bf3b-f3cd25fd267c", Gs) \
    X(Seal, "Seal", "ceb546d3-f891-4140-ae08-5f99a04bf421", Gs) \
    X(Telep2, "Telephone 2", "24b86f25-8072-4131-8e4a-899b18da88de", Gs) \
    A(DoorCr, "Door Creaking", Gs) \
    A(Door, "Door", Gs) \
    A(Scratc, "Scratch", Gs) \
    X(WinChi, "Wind Chimes", "c5f27eba-b918-4b24-8cd4-013b553f60ff", Gs) \
    X(Scrat2, "Scratch 2", "f572bbfc-b2d3-4bc3-b76f-c1c5d43c969d", Gs) \
    X(ScrKey, "Scratch Key", "46227492-b02e-44e4-a6ba-0c7aae4bdab2", Gs) \
    X(TapRew, "Tape Rewind", "4e539cea-9413-4276-9b9c-3e9bc39d5806", Gs) \
    X(PhoNoi, "Phono Noise", "b32241a6-78c0-4805-9e08-0d9e3ed3707c", Gs) \
    X(MC500B, "MC-500 Beep", "51755802-e9be-4db5-9831-8f1299e7b107", Gs) \
    X(Scrat3, "Scratch 3", "83d3530a-eb0f-46e2-8c26-d37d9d1ac538", Gs) \
    X(Scrat4, "Scratch 4", "931a6c75-0e93-45cb-81df-584cf0f2a55d", Gs) \
    X(Scrat5, "Scratch 5", "522a8b16-c5a9-467c-a85a-2aec425182d5", Gs) \
    X(Scrat6, "Scratch 6", "422f2229-6409-416c-bc08-43c0d2c91244", Gs) \
    X(Scrat7, "Scratch 7", "0af4930f-1d05-4333-85fa-a25a89993dca", Gs) \
    X(CaEngi, "Car-Engine", "0cce2c82-2a0a-475d-af22-e82b531172b9", Gs) \
    X(CaStop, "Car-Stop", "55dfafbb-9092-4775-8e70-5201c0529d9e", Gs) \
    X(CaPass, "Car-Pass", "97b00753-4fdf-4860-8663-b5a09f152a65", Gs) \
    X(CarCra, "Car-Crash", "119992c0-0775-47d8-8c3c-123ce36ce0c2", Gs) \
    A(Siren, "Siren", Gs) \
    A(Train, "Train", Gs) \
    A(Jetpla, "Jetplane", Gs) \
    A(Starsh, "Starship", Gs) \
    A(BurNoi, "Burst Noise", Gs) \
    X(Calcul, "Calculating", "74aa0705-f2d1-40f4-bd4d-5e67eb493c51", Gs) \
    X(PerBan, "Percussion Bang", "2d88ad0e-d68c-4139-b008-eb74b5273b79", Gs) \
    X(Burner, "Burner", "34e831e6-6cec-469f-b444-1b1fb1ca4215", Gs) \
    X(GlaGla, "Glass & Glam", "7222aea7-f892-4a18-a7d7-2b8100204f33", Gs) \
    X(IceRin, "Ice Ring", "e883e699-e535-4d7c-86e0-8fcfcfa5ec0d", Gs) \
    X(OveBlo, "Over Blow", "bca7022b-cc63-4fab-8109-ca7f436ed67f", Gs) \
    X(CraBot, "Crack Bottle", "855ecf0d-c6ce-484b-a848-7575a381348f", Gs) \
    X(PouBot, "Pour Bottle", "a85a8345-fba1-407d-b9da-231e271d1932", Gs) \
    X(Soda, "Soda", "9e32b848-47f4-4b39-aa7d-653a6a74064a", Gs) \
    X(OpCDTr, "Open CD Tray", "311c6762-c510-4504-bb94-6e2e13ada724", Gs) \
    X(AudSwi, "Audio Switch", "df30c0c6-f0d0-4b3c-8905-6f0cedaa62f8", Gs) \
    X(KeyTyp, "Key Typing", "55d10ed0-75b9-47e7-8144-f16d982d9fb4", Gs) \
    X(SteLo1, "Steam Locomotive 1", "b4f53f2a-898b-4ca1-b536-b08e61f2ebd9", Gs) \
    X(SteLo2, "Steam Locomotive 2", "b12fd603-6b52-4dae-95c3-643ebd699060", Gs) \
    X(CarEn2, "Car Engine 2", "a18a27d0-51c5-49e6-afb0-679ab449d6a5", Gs) \
    X(CarHor, "Car Horn", "72d88b90-919e-4082-97b7-0593276f1ed5", Gs) \
    X(Boeeee, "Boeeeen", "300dd012-adcc-492b-9966-9ba3d8d4a30a", Gs) \
    X(RaiCro, "Railway Crossing", "a10f65f7-e928-475c-a660-752239f14949", Gs) \
    X(Compre, "Compresser", "7967d142-0c00-4ab1-a01f-070e35b40a92", Gs) \
    X(SwoBoo, "Sword Boom!", "9f0c2b40-4ff8-4571-9741-3b299bd98052", Gs) \
    X(SwoCro, "Sword Cross", "c38ce7ac-36f7-42dc-954c-d04086c05e9f", Gs) \
    X(Stab1, "Stab! 1", "902b43f7-455b-46f2-8190-77e6e00b2d52", Gs) \
    X(Stab2, "Stab! 2", "9174f906-cc98-492b-9814-c23a7a170576", Gs) \
    A(Laughn, "Laughing", Gs) \
    A(Scrmng, "Screaming", Gs) \
    A(Punch, "Punch", Gs) \
    A(HrtBet, "Heart Beat", Gs) \
    A(Footst, "Footsteps", Gs) \
    X(Appla2, "Applause 2", "c2b6af1c-5ac5-46b4-9220-d03e6745455a", Gs) \
    X(SmaClu, "Small Club", "88e098c8-7648-424b-a5ac-288b54f94df7", Gs) \
    X(AppWav, "Applause Wave", "d9c1ae7f-22bf-4c83-9303-99b6a3b6a82b", Gs) \
    X(BabLau, "Baby Laughing", "0be3e6d8-9807-4155-9702-89e5f9f65c43", Gs) \
    X(VoiOne, "Voice One", "e2a483e9-f2cf-4165-9ae0-3f3c12f8b09b", Gs) \
    X(VoiTwo, "Voice Two", "41c64bf5-a5b6-4fd2-bbe4-4ae7b43b7735", Gs) \
    X(VoiThr, "Voice Three", "9b319c2a-ef33-45a3-ad40-4f6759edddb0", Gs) \
    X(VoiTah, "Voice Tah", "78383672-7b8b-4b09-b2d5-f944449830ca", Gs) \
    X(VoiWhe, "Voice Whey", "3afdea98-75d8-4e21-8637-240db861cc14", Gs) \
    X(VoiKik, "Voice Kikit", "d7bbcade-f4e0-4101-9e04-6f792781d4fd", Gs) \
    X(VoiCom, "Voice ComeOn", "79a731be-3e48-4395-a52e-f5344922d392", Gs) \
    X(VoiAou, "Voice Aou", "9e43b271-8dad-4ac5-8ba4-be06d7455fe2", Gs) \
    X(VoiOou, "Voice Oou", "998cb137-a878-4b2a-8002-11f7fab82716", Gs) \
    X(VoiHie, "Voice Hie", "a1f60390-081c-4d00-8bfc-70baa6b25454", Gs) \
    A(MchGun, "Machine Gun", Gs) \
    A(Laser, "Lasergun", Gs) \
    A(Explos, "Explosion", Gs) \
    X(Erupti, "Eruption", "90000b7c-8736-412c-a032-58c8c2ac0dde", Gs) \
    X(BigSho, "Big Shot", "f259cf7d-7b74-447d-9eb9-d01ba42e8df2", Gs) \
    X(Explo2, "Explosion 2", "f391b2e7-1473-4dff-9399-5be9981261e9", Gs) \
    /* XG */ \
    X(GrPiKS, "Grand Piano KSP", "e01abb9c-5959-4941-b173-249bfd300e47", Xg) \
    X(GrPiDa, "Grand Piano Dark", "3348e6b4-5765-4602-8aea-ff601408cf90", Xg) \
    X(MeGrPi, "Mellow Grand Piano", "379efe58-2ea7-413e-9d82-60bd3505f5a6", Xg) \
    X(PianSt, "Piano Strings", "b6aa5fba-49a6-4148-8960-464e5aa4443a", Xg) \
    X(DrePia, "Dream Piano", "cb11a737-5010-4d15-a486-c99f9ad4fc0a", Xg) \
    X(CoGrPi, "Concert Grand Piano", "d988a66f-b5ea-438f-a961-98aa50be226e", Xg) \
    X(CoGrPK, "Concert Grand Piano KSP", "ac5ee9fc-748f-4718-b1b8-71afe9ed07c4", Xg) \
    X(DoCoGr, "Double Concert Grand", "f22b97c1-3ca6-4882-9617-0204cdf26a3f", Xg) \
    X(MiGrP1, "MIDI Grand Piano 1", "15f172e3-a9fd-4798-8460-21e547108c76", Xg) \
    X(MiGrP2, "MIDI Grand Piano 2", "758ffc1f-8130-4be9-96b5-30a66bce8ba4", Xg) \
    X(OlAcPi, "Oldest Acoustic Piano", "63d77082-c245-4fd0-94cb-39d8f264e37f", Xg) \
    X(BrPiKS, "Bright Piano KSP", "289605d5-4db7-474d-9b71-937a2761b307", Xg) \
    X(StBrPi, "Stereo Bright Piano", "7a497d6d-109f-43c1-b656-bc4082f3bca5", Xg) \
    X(ReBrPi, "Resonant Bright Piano", "5576f265-9c75-4d59-b7c7-668e4b16c8f5", Xg) \
    X(DeBrPi, "Detuned Bright Piano", "a7bd9709-a730-4c56-82bb-0b702ff6b911", Xg) \
    X(SyPaPi, "Synth Pad Piano", "96d9e5a9-7a4e-4008-8730-d840fe8af40b", Xg) \
    X(BrCoGr, "Bright Concert Grand", "e65fea35-f983-4977-9e3d-40de2d50b3ea", Xg) \
    X(BrCoGK, "Bright Concert Grand KSP", "ecf5e711-19bb-4851-ab45-364486a63a2e", Xg) \
    X(MiGrP3, "MIDI Grand Piano 3", "e45cb32c-f71e-4143-890b-f1ea34cd14a0", Xg) \
    X(MiGrP4, "MIDI Grand Piano 4", "0c6a95e6-abe5-47ae-8eb1-9d15d8d77b47", Xg) \
    X(OldPia, "Old Piano", "316e87e2-3122-4193-8dfb-01612b8c387f", Xg) \
    X(ElGrPK, "Electric Grand Piano KSP", "90910738-a34c-4ed3-a914-159d2308b14f", Xg) \
    X(DeCP80, "Detuned CP80", "d7afb471-56fe-4a19-83ad-8dc135c09f7d", Xg) \
    X(SyntCP, "Synth CP", "eef8482e-3343-4eab-b722-0e129a9a288e", Xg) \
    X(LayCP1, "Layered CP 1", "4d5f4cde-dfb3-4a1a-9251-8f6782c709e9", Xg) \
    X(LayCP2, "Layered CP 2", "16b4b406-cbd9-41da-8329-4da4e9fbdfd6", Xg) \
    X(HoToPK, "Honky-tonk Piano KSP", "cfc90fc1-1419-4b86-9870-19cde291af68", Xg) \
    X(ElPi1K, "Electric Piano 1 KSP", "8b9112d6-e03e-49b6-bd53-82fd14804475", Xg) \
    X(MeElP1, "Mellow Electric Piano 1", "3174ad94-d6a1-49be-bff3-78f0bf2a18bc", Xg) \
    X(ChElP1, "Chorus Electric Piano 1", "f2576510-7ff3-4b0f-acbf-06200cf9f2ce", Xg) \
    X(HaElPi, "Hard Electric Piano", "3ce7a18f-f84e-41b8-bcd1-81dcf6f514f7", Xg) \
    X(VeCEP1, "Velocity Crossfade Electric Piano 1", "430d5a85-e148-433d-a048-252f574ec055", Xg) \
    X(ElP601, "60's Electric Piano 1", "035ab9ae-885c-4df3-9376-6ffaea62b157", Xg) \
    X(OlElPi, "Old Electric Piano", "014bf43b-ca1e-4bc6-88b9-7fa431145d0e", Xg) \
    X(Tribec, "Tribecca", "de1ad0dc-4dbe-46dc-b0aa-d7cfa68ef4fd", Xg) \
    X(Diplo1, "Diploid 1", "788703b8-6490-4d1c-8781-0d8a4a091808", Xg) \
    X(Flops, "Flops", "6da4df7f-51b0-45ea-bf7b-292bc8a71fbd", Xg) \
    X(Soho, "Soho", "0d953507-7fc9-47f1-bebd-ce6f471b9e99", Xg) \
    X(FloDet, "Flops Detuned", "cfc48798-79fb-47fb-8f8c-5bd2f0add401", Xg) \
    X(Diplo2, "Diploid 2", "b71a7c6e-8352-4f1a-9c39-f4b35c078ede", Xg) \
    X(Brookl, "Brooklyn", "75718454-0e5d-46e3-820e-49cb5c64bccc", Xg) \
    X(Diplo3, "Diploid 3", "1eedd5ce-a115-4f65-af96-ac19c2dd8d33", Xg) \
    X(PhunDX, "Phunky DX", "8e2942d8-5b95-4a39-ad9b-25365f2a2441", Xg) \
    X(NasaDX, "Nasal DX", "bb29ff1c-7f1a-46b0-bf14-729fc79bf9b9", Xg) \
    X(NaDXDe, "Nasal DX Detuned", "3e098c43-ea5b-4274-8872-2d0b38096a54", Xg) \
    X(Din, "Din", "c14a06cb-fd2e-42b4-b020-7c52d4b7e8c4", Xg) \
    X(WaElP4, "4 Way Electric Piano", "7fd6416e-b470-46fe-a3c5-2ca73b1339eb", Xg) \
    X(EaElPi, "Easy Electric Piano", "1e30a36e-3e48-4582-b328-b282c45aad5e", Xg) \
    X(SiElPi, "Sine Electric Piano", "231a9eb2-cee9-4243-bf7d-c14f2a0e6f5f", Xg) \
    X(CheElP, "Cheap Electric Piano", "b1429ede-b09f-4422-919c-12e24d566bb4", Xg) \
    X(ElPi2K, "Electric Piano 2 KSP", "a4c62314-acb4-4164-861e-5dafa028ca3a", Xg) \
    X(ChElPD, "Chorus Electric Piano Decay", "509751e3-f919-4d1d-910a-9b59cc679100", Xg) \
    X(ChElP2, "Chorus Electric Piano 2", "4148333e-ef60-4629-bb9d-e2460e5537a4", Xg) \
    X(DXElPH, "DX Electric Piano Hard", "6240ff92-1f64-4f7c-afe3-9b6711c12ad7", Xg) \
    X(DXLege, "DX Legend", "1820eda7-dd1e-49d1-9476-21df14118dc1", Xg) \
    X(DXPhEP, "DX Phase Electric Piano", "311de70e-7786-4e8f-b8d7-dff87b8090ee", Xg) \
    X(DXAnEP, "DX + Analog Electric Piano", "63eb2a66-8587-4b18-83fe-1f244d7b99c0", Xg) \
    X(DXKoEP, "DX Koto Electric Piano", "7a68500d-c8a4-4966-aaf9-243e524a9ac1", Xg) \
    X(VeCEP2, "Velocity Crossfade Electric Piano 2", "1440f48a-e138-44c8-b4ee-438aa4f78d27", Xg) \
    X(ChElPK, "Chorus Electric Piano KSP", "b5ae7800-0f1f-4bb9-bf86-0e69e909a020", Xg) \
    X(DXMall, "DX Mallet", "2aab5c16-a946-4f40-9d24-6eb54205d6b7", Xg) \
    X(Shirak, "Shirakawa", "f5e0db5c-3fc2-4d31-9263-aa31d5121c98", Xg) \
    X(OlElPT, "Old Electric Piano Tine", "1a25e8ce-a8f5-4ab4-87cd-7f675efabc7b", Xg) \
    X(Flips, "Flips", "d0572a59-cc07-4785-8d11-d57bae720544", Xg) \
    X(FliDet, "Flips Detuned", "9eeb5635-f3b9-4822-828d-f5d9e5e2ae6d", Xg) \
    X(Flicks, "Flicks", "56f03318-2335-446d-a8ff-9becbbc79b2a", Xg) \
    X(FlicDe, "Flicks Detuned", "f2108fef-3f89-4c2d-8ec3-5a6dde69e09e", Xg) \
    X(BrigDX, "Bright DX", "bffb702c-1c34-49e6-9e75-9724e0beafb2", Xg) \
    X(BrDXDe, "Bright DX Detuned", "659f1cfb-c400-4b65-9ffe-9b8712a9f563", Xg) \
    X(Kitaya, "Kitayama", "b1f5ea12-eec8-46b6-b176-69aeabb641d7", Xg) \
    X(Turnp1, "Turnpike 1", "74106745-cf97-488a-bd08-6e1b058cea80", Xg) \
    X(Turnp2, "Turnpike 2", "f57efa01-5dc8-48ef-b588-94d0899a2316", Xg) \
    X(Cerrit, "Cerritos", "689cef38-5c82-4f86-8283-66289f0343ef", Xg) \
    X(Sunset, "Sunset", "918a1ffe-763d-4bf6-892a-fcf42e7a296e", Xg) \
    X(SoftDX, "Soft DX", "428d06a8-757d-41a6-beb4-732ddb4cc36a", Xg) \
    X(ResoDX, "Resonant DX", "97856471-48bc-493b-b7ba-8ebad58a6122", Xg) \
    X(PierDX, "Piercing DX", "5f5d447d-f1b6-4a47-86c3-3dfb9e68ee1a", Xg) \
    X(ShivDX, "Shivering DX", "4bdcd373-6706-474e-8d89-af2bf5fca34b", Xg) \
    X(ShDXPl, "Shivering DX Plus", "4237d4fa-d5e3-4f10-aeef-1c42f811944e", Xg) \
    X(RattDX, "Rattling DX", "f94d5235-ac78-494e-baad-af3e9d8afe8f", Xg) \
    X(RaDXPl, "Rattling DX Plus", "935e07e1-edf5-48df-bde6-684d1c112183", Xg) \
    X(TinkDX, "Tinker DX", "d401379b-eb0d-4e72-a80a-41dc7db89d22", Xg) \
    X(TiDXPl, "Tinker DX Plus", "f8b0ac86-7fc7-4f45-b19f-09f18d490235", Xg) \
    X(HarKSP, "Harpsichord KSP", "cbf86597-a847-441f-ac74-21d1cfbde1b7", Xg) \
    A(Harps2, "Harpsichord 2", Xg) \
    X(HarDet, "Harpsichord Detune", "000b79da-bc98-4fb7-b41a-af49261863a9", Xg) \
    A(Harps3, "Harpsichord 3", Xg) \
    X(EleHar, "Electric Harpsichord", "a8742884-9bbf-4490-a0b9-1ecfc6d0f7ae", Xg) \
    A(SynHps, "Synth Harpsichord", Xg) \
    X(ClaKSP, "Clavi KSP", "d89de54a-1ca6-4a5b-a31a-982ea442e467", Xg) \
    X(ClaWah, "Clavi Wah", "74b7ddf7-92cd-4966-9c82-b417249f7cd7", Xg) \
    X(CosCla, "Cosmic Clavi", "1d2450d5-1447-429f-93e9-0e28bf230a6e", Xg) \
    X(PulCla, "Pulse Clavi", "4343cdb8-4274-405c-be4a-0f075fb97a60", Xg) \
    X(PieCla, "Pierce Clavi", "cf910a8c-adb0-4f7b-b215-dc14ec125dd0", Xg) \
    X(CleCla, "Clear Clavi", "4cced40f-16f2-41bf-9c4d-5d683856e55c", Xg) \
    X(SweCla, "Sweep Clavi", "ed55a74b-6ed1-4856-bbe8-a41512c2eed1", Xg) \
    X(SynCla, "Synth Clavi", "1c9c7727-06c1-42f3-a561-8f292b2921ff", Xg) \
    X(SupCla, "Super Clavi", "f06bc449-e541-4744-90b0-155670fc8450", Xg) \
    X(GuiCla, "Guitar Clavi", "50ba60fb-43c9-4efe-9130-fb130e886747", Xg) \
    X(HarPlu, "Hardy Pluck", "24f60422-e504-4c7a-8369-96ecca602684", Xg) \
    X(HaPlPl, "Hardy Pluck Plus", "1cd9bfb7-7ff6-4dc4-a62b-56c2d1ed8af1", Xg) \
    X(FMClDo, "FM Clavi Double", "115126a9-f8ce-427f-9c78-972fe5834f18", Xg) \
    X(RobCla, "Robot Clavi", "562e349e-9f54-41a2-a62c-493a79bad4d9", Xg) \
    X(FMCele, "FM Celesta", "2bf7a31a-1e4c-46ea-bbcc-7ea073ce82a5", Xg) \
    X(Orgel, "Orgel", "16a61a7b-35ca-4105-abbd-7e3711e527b3", Xg) \
    X(SmaOrg, "Small Orgel", "b22d30a9-990f-45a6-939e-70793d6b81e0", Xg) \
    X(VibKSP, "Vibraphone KSP", "9a33220e-88ab-4a67-874b-e0f252d19ce9", Xg) \
    X(HarVib, "Hard Vibraphone", "142101a7-1c66-4eb8-bfc0-2d65094a0c37", Xg) \
    X(MarKSP, "Marimba KSP", "24ac1cbf-5a69-481d-a553-268f9594f28c", Xg) \
    X(SinMar, "Sine Marimba", "0dc8462d-fcb2-4710-beea-78a05c6a0d62", Xg) \
    X(Balafo, "Balafon", "499d585f-7d9d-4080-9cb9-679befa296ac", Xg) \
    X(Balimb, "Balimba", "cc22b163-4271-41ae-818c-ac436fd62103", Xg) \
    X(LoDrum, "Log Drums", "03bfc335-07bb-447a-8e06-22846ce41f7d", Xg) \
    X(ChuBel, "Church Bells", "f8de8aa7-9d02-4910-8f78-9be31db563fc", Xg) \
    A(Carill, "Carillon", Xg) \
    X(Dulci2, "Dulcimer 2", "84a7b5de-d857-4613-8700-4685ad3cc5ef", Xg) \
    A(Cimbal, "Cimbalom", Xg) \
    X(Santur, "Santur", "c650b221-f915-41bb-bca9-ca8b16836962", Xg) \
    A(YanQin, "Yang Qin", Xg) \
    X(StDrOr, "Stereo Drawbar Organ", "f363513a-4481-4bcb-982a-d08c63e8e067", Xg) \
    A(DeDrOr, "Detuned Drawbar Organ", Xg) \
    X(DrO601, "60's Drawbar Organ 1", "19134813-c127-4575-baa8-7db4977be4d0", Xg) \
    X(DrO602, "60's Drawbar Organ 2", "7c495800-61ce-4a08-b6b9-1b04e15aff5f", Xg) \
    X(DrO701, "70's Drawbar Organ 1", "99657377-1f25-438b-8be8-55b74f239984", Xg) \
    A(DraOr2, "Drawbar Organ 2", Xg) \
    X(DrO603, "60's Drawbar Organ 3", "85a48dad-5754-42c8-96f4-8c49f5d91438", Xg) \
    A(EvBaOr, "Even Bar Organ", Xg) \
    X(N23O16, "16+2\"2/3 Organ", "b916e0f6-4799-492e-9fba-350314791279", Xg) \
    A(OrgBas, "Organ Bass", Xg) \
    X(DrOr70, "70's Drawbar Organ", "40ca990c-40fd-4550-8a35-3f793bc4427b", Xg) \
    X(CheeOr, "Cheezy Organ", "3fbd538c-1ca2-49d7-a431-fda541de6169", Xg) \
    X(DraOr3, "Drawbar Organ 3", "d98808b6-c226-4894-9fe2-9ec9eb047718", Xg) \
    X(StaOrg, "Stadium Organ", "839d2fc9-dc33-4faf-8105-8dc56ea270fe", Xg) \
    X(StaOr2, "Stadium Organ 2", "ccf3c0da-a300-4064-8937-8bfef345e9a9", Xg) \
    X(GosOrg, "Gospel Organ", "f7a84f66-45bb-4a95-873e-f7108c15ab00", Xg) \
    X(ClGoOr, "Click Gospel Organ", "cb3b227a-61cf-456b-a6fd-12f9d1e35479", Xg) \
    X(ChaOrg, "Chapel Organ", "aef9ee16-bd33-477b-b534-1e01b9630e95", Xg) \
    X(DimChO, "Dim Chorus Organ", "28655aee-98c0-4ad8-b42d-c169fe5b275a", Xg) \
    X(DawOrg, "Dawn Organ", "94964cb3-7a7a-4996-bebb-1f7b1071781a", Xg) \
    X(Mellor, "Mellorgan", "7213d476-a6e8-4955-9c85-e2d5a6d163ab", Xg) \
    X(Fuzzor, "Fuzzorgan", "4c0799d1-5d81-4b51-be0e-9157597c6b28", Xg) \
    A(FMOrg, "FM Organ", Xg) \
    X(DrO703, "70's Drawbar Organ 3", "aef9c84b-6469-4081-ac6f-2842494c0f2d", Xg) \
    X(MooOrg, "Mood Organ", "1e3b5776-c5cd-4176-ab7f-0b8039a0452b", Xg) \
    X(PeO701, "70's Percussive Organ 1", "859645d0-cdbe-4814-9c29-a83dcb258e1b", Xg) \
    A(DePrOr, "Detuned Percussive Organ", Xg) \
    X(LigOrg, "Light Organ", "a7cea116-6ebc-4a93-8a6d-4fe23add2a39", Xg) \
    A(PerOr2, "Percussive Organ 2", Xg) \
    A(JazOrg, "Jazz Organ", Xg) \
    X(WaJaOr, "Warm Jazz Organ", "d271ab61-ef58-45b3-bac8-a05643ef6c8d", Xg) \
    X(CliOrg, "Click Organ", "330f117f-0228-455d-9472-b0d98b3e53e6", Xg) \
    X(GraOrg, "Grace Organ", "86d49946-2a33-4c69-a401-e8abd61d0ab6", Xg) \
    X(CruGra, "Crunchy Grace", "86b5b08e-cb62-4428-b366-ba089585453a", Xg) \
    X(DiClOr, "Dim Click Organ", "ef94dbc2-d582-4659-bb22-1f652ca3911f", Xg) \
    X(DusOrg, "Dusk Organ", "42c49d09-abbb-410f-8f48-2545a271a175", Xg) \
    X(FMClOr, "FM Click Organ", "04df09ab-f90d-45af-ba97-0b8f308d9300", Xg) \
    X(SpoOrg, "Spoony Organ", "ffed839c-7d7b-4b09-860f-c25c5877f175", Xg) \
    X(SuRoOr, "Super Rotary Organ", "ad824cd9-db4d-4e3f-a337-1b6d46dc43f8", Xg) \
    X(LoFiOr, "Lo Fi Organ", "eaaf5474-b920-4291-bd04-0760ff5ad6cb", Xg) \
    X(BeeOrg, "Beep Organ", "5db489a2-6670-4f63-849a-f81d7d9a359b", Xg) \
    X(BelOrg, "Belief Organ", "64c4b6c2-a118-4a22-bcbd-23d8a128ac25", Xg) \
    X(SnaOrg, "Snap Organ", "b1ef80da-2c40-46ec-911f-528bc21e4759", Xg) \
    X(RotOrg, "Rotary Organ", "481c0dbd-db52-4ed9-a36a-b07e04d335c9", Xg) \
    X(SlRoOr, "Slow Rotary Organ", "fbb97698-0a05-4402-8145-80077cbe6ee6", Xg) \
    X(FaRoOr, "Fast Rotary Organ", "4e00c658-5490-41c7-8b5c-e3f51b044909", Xg) \
    X(GlRoOr, "Glacial Rotary Organ", "aee1b959-63b9-47ce-a272-2fb712239ccc", Xg) \
    A(ChuOr3, "Church Organ 3", Xg) \
    A(ChuOr2, "Church Organ 2", Xg) \
    X(NoDaOr, "Notre Dame Organ", "e01e944b-5634-4aba-9c45-496fb2fd0493", Xg) \
    A(OrgFlu, "Organ Flute", Xg) \
    X(TrOrFl, "Tremolo Organ Flute", "bd0f7a68-74b7-407d-b1e3-f4a91b9429c4", Xg) \
    X(ReOrDe, "Reed Organ Detuned", "2a73bc95-6831-468f-9985-8018e2c486e1", Xg) \
    A(PufOrg, "Puff Organ", Xg) \
    X(SyReDO, "Synth Reed Dark Organ", "f86177d6-ca49-42ee-9bc8-3a8019a0ec9e", Xg) \
    X(AccoIt, "Accord It", "a4f1fb25-2571-4c4f-950b-07517eae11ea", Xg) \
    A(Harmn2, "Harmonica 2", Xg) \
    X(TanAc2, "Tango Accordion 2", "0246673f-934f-4ffd-8acd-1cde6d31f16e", Xg) \
    X(TigAcc, "Tight Accordion", "e9dbe709-1813-43f9-b140-2647f2805483", Xg) \
    X(TiAcDe, "Tight Accordion Detuned", "3d931a5c-7c70-4a21-be97-9b1799a1402c", Xg) \
    X(NylGu2, "Nylon Guitar 2", "18b142ab-778a-47ac-8a26-ef3655418532", Xg) \
    X(NylGu3, "Nylon Guitar 3", "5567a657-f270-4616-b136-ef540da0476e", Xg) \
    X(NyGuDe, "Nylon Guitar Detuned", "65f8b184-4cff-47fa-bffd-a4431e9ae307", Xg) \
    X(Waysid, "Wayside", "d7ec9f1c-1311-4835-a0ee-34aeaa8b4a8c", Xg) \
    X(VeGuHa, "Velocity Guitar Harmonics", "d0b1e6fe-6e2f-4bd9-a357-f930474c9290", Xg) \
    X(SpaGui, "Spanish Guitar", "08c6489a-6541-4f5d-8f2f-ee5c1ad5158a", Xg) \
    X(SpGuHa, "Spanish Guitar Hard", "49e21507-03b5-436b-b97a-ccb3a5948be7", Xg) \
    X(SpGuMe, "Spanish Guitar Mellow", "9e4fe48a-e2f4-4fa4-b824-1e11de20299e", Xg) \
    X(SpGuDe, "Spanish Guitar Decay", "cf8fd19a-4f96-4641-ae73-2d916b1068d7", Xg) \
    A(Ukulel, "Ukulele", Xg) \
    X(SteGu2, "Steel Guitar 2", "b02b6c84-b351-4346-b07f-af4819de46f5", Xg) \
    X(StGuDe, "Steel Guitar Detuned", "3e5374a4-90df-4622-a7b1-547327f053e4", Xg) \
    A(StrG12, "12-string Guitar", Xg) \
    X(NyStGu, "Nylon & Steel Guitar", "d894eac4-18fc-4a53-ba11-f9cdfe795c3b", Xg) \
    A(StGBod, "Steel Guitar with Body Sound", Xg) \
    X(NasGui, "Nashville Guitar", "8dc09242-dfaf-4f03-9832-d3f4c4e25c92", Xg) \
    X(NaReGu, "Nashville Resonant Guitar", "9226500c-afa8-4b94-bbba-09415fba2c44", Xg) \
    X(Na12Gu, "Nashville 12 Guitar", "9baecde5-6c7d-4241-8998-de7da348594a", Xg) \
    X(OlSaGu, "Old Sample Guitar", "d358bc4d-16eb-4576-9242-461c4695b69b", Xg) \
    A(Mandol, "Mandolin", Xg) \
    X(ManEns, "Mandolin Ensemble", "31f96105-5a68-4ef1-8532-93c14362630d", Xg) \
    A(MelGui, "Mellow Guitar", Xg) \
    X(JaAmGu, "Jazz Amp Guitar", "d006e5b8-fc1e-426b-b099-f836f4e1d0ec", Xg) \
    X(OrgGui, "Organ Guitar", "170781a6-bbd7-443c-9a83-8d2856f44db2", Xg) \
    X(OctPla, "Octave Plate", "c8b6d2d4-7a64-4b4b-b505-de71405bed29", Xg) \
    X(SuJaMG, "Super Jazz Middle Guitar", "ed8dce36-3714-4f84-96c7-251a5bb50d05", Xg) \
    X(SuJaBG, "Super Jazz Bridge Guitar", "c2cfb2b3-5305-40ef-972f-3263751f9452", Xg) \
    X(SuJaDG, "Super Jazz Detuned Guitar", "8afa9fb5-48f0-4fa3-b524-bb34208cf37c", Xg) \
    X(SuJaRG, "Super Jazz Resonant Guitar", "0f618074-f18d-476f-bfb0-75880abe07b2", Xg) \
    X(DXJaGu, "DX Jazz Guitar", "eb3423e2-805d-4f50-b884-731fcc109711", Xg) \
    X(DXJaGD, "DX Jazz Guitar Detuned", "b6acf55f-7e0c-4fb7-8c1c-50498a47e923", Xg) \
    X(PuJaGu, "Pulse Jazz Guitar", "ab9e26d5-00cd-42bc-9ee3-ff2f830028a2", Xg) \
    X(RoNeGu, "Roughcaster Neck Guitar", "e6726c56-e228-4a74-ace5-3a3590493d56", Xg) \
    X(RoMiGu, "Roughcaster Middle Guitar", "4ce9b690-e76f-4439-8848-26a1bb411160", Xg) \
    A(PedSGt, "Pedal Steel Guitar", Xg) \
    A(ChoGui, "Chorus Guitar", Xg) \
    X(ChGuLi, "Chorus Guitar Light", "479fe045-ce4b-4cf8-a17d-cbfca6bacce8", Xg) \
    X(CleGu2, "Clean Guitar 2", "138cf17a-58c6-455d-a593-a49e507a2d32", Xg) \
    A(MidTGu, "Mid Tone Guitar", Xg) \
    X(MiToGS, "Mid Tone Guitar Stereo", "6a4ace21-c6e5-4bfb-92de-262ac029c02f", Xg) \
    X(NasaGu, "Nasal Guitar", "0061cb83-4195-4ab1-b25f-0646f2e1243d", Xg) \
    X(NaGuSt, "Nasal Guitar Stereo", "6fead491-5380-49ce-913b-070f795e7435", Xg) \
    X(HaMiGu, "Hammer Middle Guitar", "b4389479-9d1f-49d8-b309-d17f920519ab", Xg) \
    X(HaBrGu, "Hammer Bridge Guitar", "5499e8b4-564c-4dd7-9456-6665b4061a3f", Xg) \
    X(HaDoGu, "Hammer Double Guitar", "924cf500-ff5c-482f-aa48-81a52ee51db9", Xg) \
    X(HaStGu, "Hammer Stereo Guitar", "5df101e4-436e-4980-a4db-4a5633714a28", Xg) \
    X(FMChGu, "FM Chorus Guitar", "50035150-0645-4bb7-9cca-b04a4fe030a8", Xg) \
    X(FMChGS, "FM Chorus Guitar Soft", "6967d12a-cb9e-4632-8d05-a8d5a0932b21", Xg) \
    X(PesGui, "Pesky Guitar", "f2f0d2ce-dd14-4634-9181-77aef6fe1e7b", Xg) \
    X(ClaGui, "Clavi Guitar", "8d63bce9-ea85-41a1-8009-062400ce240b", Xg) \
    X(FunGu1, "Funk Guitar 1", "df4dde24-6317-4887-84a9-74822c7988e8", Xg) \
    X(MuStGu, "Muted Steel Guitar", "1c435ff9-cf1e-4650-9284-381d3d91b5f2", Xg) \
    A(FunGu2, "Funk Guitar 2", Xg) \
    X(JaMaGu, "Jazz Man Guitar", "baf05dd7-ccb0-4b7a-8100-20c76f17ed37", Xg) \
    X(WreGui, "Wrench Guitar", "ef421473-f442-4f28-89f9-abc21661af95", Xg) \
    X(WrHeGu, "Wrench Heavy Guitar", "33e3898d-1736-4eb1-b541-51c207b600b0", Xg) \
    X(WrDoGu, "Wrench Double Guitar", "70b8d015-0ada-456a-9aa9-d154a617f568", Xg) \
    X(TinGui, "Tin Guitar", "4c302f81-fb6f-4b46-81db-5043d373dd5c", Xg) \
    X(GrMuGu, "Groovey Muted Guitar", "c7c39ef1-5829-4c3b-90f8-6d662bd8690f", Xg) \
    A(MutDGu, "Muted Distortion Guitar", Xg) \
    X(OvGuDe, "Overdriven Guitar Detuned", "f2370a4d-c84a-4de4-8369-c1534b9505a7", Xg) \
    X(ParGui, "Parallel Guitar", "7a0608ee-7724-4367-a0ab-b234695f7162", Xg) \
    A(GuiPin, "Guitar Pinch", Xg) \
    X(MaMiGu, "Manhattan Middle Guitar", "70e52ec1-3144-4a21-9dec-a694a46d42b6", Xg) \
    X(MaBrGu, "Manhattan Bridge Guitar", "26cdd21c-5d00-4679-953a-dd0a0b660e41", Xg) \
    X(MaDeGu, "Manhattan Detuned Guitar", "ea5cc9e8-11ba-42a7-87fa-0102d5559d97", Xg) \
    X(MaPoGu, "Manhattan Powered Guitar", "059d048e-fb45-42ff-b554-dd25e5385348", Xg) \
    A(DisRGu, "Distorted Rhythm Guitar", Xg) \
    A(DisGu2, "Distortion Guitar 2", Xg) \
    X(DisGu3, "Distortion Guitar 3", "415064e7-15ef-4dc0-a1fe-54c214821de3", Xg) \
    A(PowGu2, "Power Guitar 2", Xg) \
    X(PowGu1, "Power Guitar 1", "6920630e-1bfa-4ef4-bb7c-255a55d5be63", Xg) \
    X(DiFiGu, "Distorted Fifths Guitar", "e2b54356-e64f-47f9-a858-9e6aadbbe90a", Xg) \
    A(FedGui, "Feedback Guitar", Xg) \
    A(FedGu2, "Feedback Guitar 2", Xg) \
    X(TwDiGu, "Twin Distortion Guitar", "baba64bd-8b04-4597-a8c5-dfe1e4f36dae", Xg) \
    A(RocRG2, "Rock Rhythm Guitar 2", Xg) \
    X(RoRhG1, "Rock Rhythm Guitar 1", "a690884f-611a-4f2c-a489-b59eed8a5688", Xg) \
    X(BitGui, "Bite Guitar", "ec7c8ee3-c3ce-4bc4-9048-ade5989237c4", Xg) \
    X(BiReGu, "Bite Resonant Guitar", "7a44cd06-46df-47ba-afc2-c57eedbba896", Xg) \
    X(BiDeGu, "Bite Detuned Guitar", "39b0804a-3a47-4b1a-bbab-61c6d195d2e6", Xg) \
    X(BiPlGu, "Bite Plus Guitar", "b8750b3b-1558-4e93-b7ac-7da3ed93943b", Xg) \
    X(BurGui, "Burnout Guitar", "ab523db2-9358-4092-a7a3-ca8b0193400e", Xg) \
    X(BomGui, "Bombay Guitar", "3e7aaecd-8e39-4736-9a5f-b8cbde727bfa", Xg) \
    X(BoSuGu, "Bombay Sustained Guitar", "9fc71a68-8f0c-49f2-84c4-ba98328695f6", Xg) \
    X(Jaipur, "Jaipur", "e46faa2c-f090-43fe-bd99-a2ccb573d2b5", Xg) \
    X(AcoHar, "Acoustic Harmonics", "e25a9a0b-991d-4421-898f-bcbe30e25151", Xg) \
    A(GuiFee, "Guitar Feedback", Xg) \
    X(GuiHa2, "Guitar Harmonics 2", "a3a49b01-1fa4-4d36-9275-243ea28f5ebb", Xg) \
    X(Shimla, "Shimla", "8c512198-3581-4591-8fbc-6648f1e77fda", Xg) \
    X(JazRhy, "Jazz Rhythm", "de0ef1b1-db3b-4e5f-950f-977338886c65", Xg) \
    X(PiAcBa, "Pick Acoustic Bass", "6dd59ce9-c518-4a6a-9ef1-1b1b10113fa4", Xg) \
    X(BlinBa, "Blink Bass", "a012a386-dbe0-4880-a135-753f59cf9edd", Xg) \
    X(VeCrUB, "Velocity Crossfade Upright Bass", "6d77f664-b96f-4173-8209-5e202808352d", Xg) \
    X(BosBas, "Boston Bass", "ed62b8c1-aad5-4328-9765-e159abe65a9c", Xg) \
    X(BoBrBa, "Boston Bright Bass", "61969b8a-9e3c-470b-93c0-4ebd2bd966c8", Xg) \
    X(CooBas, "Coolth Bass", "8b4ac341-2d5f-4c87-8e13-02915c15f35c", Xg) \
    X(CoBrBa, "Coolth Bright Bass", "8958bbcc-5744-4b11-b27a-c99ae8307189", Xg) \
    X(WaSyBa, "Walking Synth Bass", "edd282b1-5b87-4a96-819a-45390c97a23b", Xg) \
    X(DiCoBa, "Dim & Cool Bass", "10b9997a-e14e-4079-adfb-6e00443d1692", Xg) \
    X(FiDaBa, "Finger Dark Bass", "5eefb769-ea7b-4724-8ef6-1f18c70876b7", Xg) \
    X(FlaBas, "Flange Bass", "81c7e816-67bc-44ba-a728-b5206e453cbb", Xg) \
    X(FiBaDe, "Finger Bass Detuned", "f3d57d2a-96b1-4d4a-b958-f214c706f796", Xg) \
    X(BaDiEG, "Bass & Distorted Electric Guitar", "9bac5186-3ca8-4d48-9c96-e49dbe807cae", Xg) \
    A(FinSlB, "Finger Slap Bass", Xg) \
    X(FiBas2, "Finger Bass 2", "82764f61-4309-4e82-9cfa-ea38d518d465", Xg) \
    X(JazzBa, "Jazzy Bass", "96d21578-eaba-427c-8e9e-573255d398bf", Xg) \
    X(ModuBa, "Modulated Bass", "360596a5-6a33-4763-809d-227f2786ec8f", Xg) \
    X(ChaBas, "Chase Bass", "0b3a01b4-bc5e-4fd4-883a-748c6ff75408", Xg) \
    X(ChReBa, "Chase Resonant Bass", "90c118cc-cfde-4259-bf54-b085b0193f8c", Xg) \
    X(BluBas, "Blue Bass", "beec4763-842f-4f3e-a499-8c3ef9f65739", Xg) \
    X(JaBas2, "Jazzy Bass 2", "9e7f7647-2dea-4c44-b5c3-4863997bfe78", Xg) \
    X(PiBas2, "Pick Bass 2", "af9fc033-2c56-40fb-9a7c-7eeaaf829411", Xg) \
    A(MutPiB, "Muted Pick Bass", Xg) \
    X(PiBaMG, "Pick Bass & Muted Guitar", "141e4a28-b677-4010-8be2-3943ff917e79", Xg) \
    X(HaPiBa, "Hard Pick Bass", "265ea2c3-de48-4d37-9abb-efe7c37e9b8d", Xg) \
    X(HaPiRB, "Hard Pick Resonant Bass", "cc03cc3d-301c-4f82-b64c-4f21c118f99c", Xg) \
    X(PiBaPl, "Pick Bass Plus", "f0187cc1-dcb5-477a-998f-11ffda635a77", Xg) \
    X(PiBas4, "Pick Bass 4", "670f7ba2-5519-4127-afff-2e0273ae2aee", Xg) \
    A(FreBa2, "Fretless Bass 2", Xg) \
    A(FreBa3, "Fretless Bass 3", Xg) \
    A(FreBa4, "Fretless Bass 4", Xg) \
    X(PoFrBa, "Powered Fretless Bass", "f3e3a72a-382d-4012-b521-60c741259ece", Xg) \
    X(PoFrRB, "Powered Fretless Resonant Bass", "81884bbe-356a-4cde-9b4c-72dc34c30c7d", Xg) \
    X(TalBas, "Talking Bass", "1ff1dce0-a2df-4c78-b41e-d82d2d82f759", Xg) \
    X(NoFrBa, "Noisy Fretless Bass", "5b24263e-5f1a-4168-8e36-1d0775eaabd8", Xg) \
    A(SynFrB, "Synth Fretless Bass", Xg) \
    X(SmFrBa, "Smooth Fretless Bass", "2dee1af9-1a5a-4a6e-8e98-b52377541a21", Xg) \
    X(CosSla, "Cosmic Slap", "36a63767-dca2-42a4-ae60-ba7da3674b15", Xg) \
    X(ResSla, "Resonant Slap", "824eb8ae-20aa-45f1-8967-946458d732b0", Xg) \
    X(PuThBa, "Punch Thumb Bass", "37a8967a-092d-4927-bfd5-b51bac9a1583", Xg) \
    X(SlaBas, "Slapper Bass", "1886a0ed-9813-4900-b351-a771eb537033", Xg) \
    X(ThSlBa, "Thumb & Slap Bass", "eb811474-39f2-4531-8cde-b8b618f5d344", Xg) \
    X(GlSlBa, "Glitzy Slap Bass", "529952cd-fa27-44a5-a2a4-22168f33cc95", Xg) \
    A(FMSlBa, "FM Slap Bass", Xg) \
    X(FMSlDB, "FM Slap Detuned Bass", "6b7723c3-2b69-4171-b4cd-94acc7613879", Xg) \
    X(BrSlSB, "Bright Slap Split Bass", "b78e8eea-0264-4727-a5b6-38cab2fc2273", Xg) \
    X(WaSlBa, "Wah Slap Bass", "68083de1-1746-45c6-bf4c-335b74bea98c", Xg) \
    X(VeSwSB, "Velocity Switch Slap Bass", "cc79c1b1-b56b-4237-9e4b-7c0bfafdeb6e", Xg) \
    X(SyBa1D, "Synth Bass 1 Dark", "3f08ad0a-d203-446e-8cc4-445955530926", Xg) \
    X(FaReBa, "Fast Resonant Bass", "7bf04dac-c881-4a58-8390-0bd27cdedf8b", Xg) \
    X(TL66, "TL66", "b4401701-245b-4d7e-8a96-9387b12b1379", Xg) \
    A(AciBas, "Acid Bass", Xg) \
    X(ResBas, "Resonant Bass", "0b687936-d1fa-48c3-a405-1f3e9635b065", Xg) \
    X(MuPuBa, "Muted Pulse Bass", "a4fceec7-cb2a-4a25-82a5-281c9c230efb", Xg) \
    X(SloAtt, "Slow Attack", "14ae1e7e-e474-4a15-8ae4-b858a484b4e2", Xg) \
    A(ClvBas, "Clavi Bass", Xg) \
    X(TeSyBa, "Techno Synth Bass", "1f84096e-589a-4792-8245-4193e0f057ed", Xg) \
    X(KicNBa, "Kick'n'Bass", "1da71a89-e1df-44a0-af98-eab0806a693f", Xg) \
    X(NEP, "NEP", "876b3fb2-ed37-4dab-a936-3bc9b970bf45", Xg) \
    X(Orbite, "Orbiter", "199a3bc5-9a29-4da6-aba6-d9dbc3e72862", Xg) \
    A(SquBas, "Square Bass", Xg) \
    X(RubBas, "Rubber Bass", "c929a164-3f18-48f3-88d8-174fd8e85a4f", Xg) \
    X(Fish, "Fish", "b2f1ca04-37f2-428e-8f35-0151e5d6eae9", Xg) \
    X(HarRes, "Hard Resonance", "8fedb081-c5c4-4ba7-88bc-bbe02207391f", Xg) \
    X(WahSaw, "Wah Saw", "b52d70a8-f65e-4f3c-a2bd-1e05459491d7", Xg) \
    X(Pluto, "Pluto", "e56b784f-c3ae-47cc-a4f2-e6e42e945bd5", Xg) \
    X(PluPlu, "Pluto Plus", "4f47f8ea-f07c-448f-bd91-fd4ceb08d358", Xg) \
    X(Stimul, "Stimuli", "f371d332-f031-428d-852a-aa4cff84ce87", Xg) \
    X(RunPul, "Running Pulse", "838fe316-78ce-48f3-aa0e-1b204a10bbdb", Xg) \
    X(TalPul, "Talking Pulse", "37b9cc81-53ae-4d27-aeec-87908380507c", Xg) \
    X(Node, "Node", "2170708a-8e53-4107-b331-f65622d2925e", Xg) \
    X(Staine, "Stainer", "3d32e948-01f4-4632-9fc3-c3bc65d9f9b5", Xg) \
    X(StaAtt, "Stainer Attack", "a9c73669-c519-4cf7-8927-2ab14fb29724", Xg) \
    X(SweSqu, "Sweep Square", "c1c1ab43-e6af-47fe-852f-60e5e86cbad6", Xg) \
    X(SwSqPl, "Sweep Square Plus", "48baba50-0a00-45c0-b6f2-75a8a8d1e32e", Xg) \
    X(Stinks, "Stinks", "905a2ad5-a4be-4fdc-a456-f08ebe691a75", Xg) \
    X(StiRes, "Stinks Resonant", "0478a265-038d-475b-8be9-11905af6ffa8", Xg) \
    X(ResSqu, "Resonant Square", "109648d8-c786-4f6f-b170-5e64d025a63b", Xg) \
    X(Dagger, "Dagger", "0c14dd4f-abf4-4136-bd22-015d7de743e0", Xg) \
    X(Zinc, "Zinc", "7dba4d58-9d76-405a-924a-66ccd78db62e", Xg) \
    X(Sweepw, "SweePWM", "d74e95fb-87bc-4995-8996-e4866326ef21", Xg) \
    X(SweSte, "SweePWM Stereo", "157ea0b6-9dbb-4297-a0e8-e9df37385b08", Xg) \
    X(SloWah, "Slow Wah", "7211a180-5607-4614-b541-f554e99a4a50", Xg) \
    X(Crook, "Crook", "d7f3f802-ffdd-44a5-a57a-4f80d9eb61e4", Xg) \
    X(FaFrBa, "Fast Fretless Bass", "d5164419-c094-4f0e-8e1c-63e1751681a9", Xg) \
    X(Rubb30, "Rubber30", "8c757cd0-07be-4d43-a4db-daeb7d845cf4", Xg) \
    X(FaReB2, "Fast Resonant Bass 2", "48aea6c9-48b4-462a-92f7-ef91c8405d28", Xg) \
    X(MinBas, "Minneapolis Bass", "bb6b1194-944e-4972-9d81-a3a90afea152", Xg) \
    X(MiaBas, "Miami Bass", "648a7ef8-3e4b-4a61-bc77-ad8b24f1e8c6", Xg) \
    X(ReTaBo, "Resonace Talking Box", "6520742e-7ce3-4bd7-8940-46d04e33acbd", Xg) \
    A(Hammer, "Hammer", Xg) \
    X(MeSyBa, "Mellow Synth Bass", "b58b8f1a-9154-4ad8-8b91-de32d3415df1", Xg) \
    X(SequBa, "Sequenced Bass", "b553952b-ea66-4b43-9b18-3439a6f715c4", Xg) \
    X(ClSyBa, "Click Synth Bass", "10152839-e22f-4eb8-aa4b-04631708ff44", Xg) \
    X(SyBa2D, "Synth Bass 2 Dark", "a4ef05b2-1733-480f-a9ea-9e54c53c0f46", Xg) \
    X(Zealot, "Zealot", "52a4f8cf-defd-4a2c-979c-b7ab335a241a", Xg) \
    X(SmSyBa, "Smooth Synth Bass", "eeb599a1-71a6-4e4a-bd0f-f37fa4fa873b", Xg) \
    X(MoSyBa, "Modular Synth Bass", "7a1c7155-7460-490e-8417-593fe34f16e4", Xg) \
    X(DXBass, "DX Bass", "1c574cc8-1a10-493b-bf8d-549b1ea393ed", Xg) \
    X(DXBaBr, "DX Bass Bright", "0f66417f-acdc-47ba-ae17-7f6f4f7a10ff", Xg) \
    A(XWirBa, "X Wire Bass", Xg) \
    A(AttPul, "Attack Pulse", Xg) \
    X(CSLigh, "CS Light", "c20a25fa-2167-4d45-bfc6-31c188c84819", Xg) \
    X(MetBas, "Metal Bass", "2e46c55f-29b5-4486-8aec-5264f80b25d5", Xg) \
    X(FoOsBa, "Forced Oscillation Bass", "564f9dcf-1a38-46f8-8e99-090c3406b3f7", Xg) \
    X(Cubit, "Cubit", "d3d4c9d3-f30b-48ab-ba4a-f626c436a18d", Xg) \
    X(CubPlu, "Cubit Plus", "e5247857-93ff-4707-ab97-9915540f0881", Xg) \
    X(Keel, "Keel", "49047e14-6a4e-4c2f-8305-12699b5f801d", Xg) \
    X(KeePow, "Keel Powered", "92485990-2a2b-4ce2-ab8a-c19160156139", Xg) \
    X(PlaPul, "Plain Pulse", "05e21649-0ae1-4dfa-96f7-af3e2e41caa9", Xg) \
    X(PowPul, "Powered Pulse", "b866d97d-76a7-42b4-900a-dd5e28eba532", Xg) \
    X(PoPuBr, "Powered Pulse Bright", "a7f69bed-2c1e-4c0f-8b00-a2cd3298e14c", Xg) \
    X(PowSaw, "Powered Sawtooth", "fb9fde78-c8fd-4e7e-bff7-a03a25707d3a", Xg) \
    A(SmoBas, "Smooth Bass", Xg) \
    X(SynAtt, "Synth Attack", "3c23ef61-4666-48f6-8f85-254d85a4661f", Xg) \
    A(SloVio, "Slow Violin", Xg) \
    X(UniVio, "Unison Violin", "b58f348b-4db4-4758-8123-e36a87e4457b", Xg) \
    X(CadVio, "Cadenza Violin", "248f6a62-9660-4923-bb78-7aacfb63faaa", Xg) \
    X(CaDaVi, "Cadenza Dark Violin", "26132b31-bbf4-424b-850e-5b077c4a4c60", Xg) \
    X(VioSec, "Violin Section", "c1300a79-a97f-45c1-a6ed-bbaabedd7ea4", Xg) \
    X(HaAtVS, "Hard Attack Violin Section", "166961a3-40db-4067-b226-4b435f2d25e0", Xg) \
    X(SlAtVS, "Slow Attack Violin Section", "cb29d9bb-4bd2-4482-b0cb-1d9f054cf81e", Xg) \
    X(VioDou, "Viola Double", "574a1bed-a545-4443-86f5-5fe9f2638da3", Xg) \
    X(SonVio, "Sonata Viola", "d72b8a33-63ae-4d2f-be5f-3383b63e45c6", Xg) \
    X(ViolSe, "Viola Section", "298ebb61-fd19-46cb-8275-3eb21212e5b4", Xg) \
    X(HaAViS, "Hard Attack Viola Section", "3544c2fc-5bbb-4fc2-9fdd-b43d874269ba", Xg) \
    X(SlAViS, "Slow Attack Viola Section", "97282f6a-0dab-46d1-adf2-23176b05e4d4", Xg) \
    A(CelSec, "Cello Section", Xg) \
    X(HaAtCS, "Hard Attack Cello Section", "9ec686ae-9b44-4e05-9cd5-f3e39ab7b2bb", Xg) \
    X(SlAtCS, "Slow Attack Cello Section", "434c50d9-e747-4d9a-94c0-be3007470579", Xg) \
    A(ConSec, "Contrabass Section", Xg) \
    X(HaACoS, "Hard Attack Contrabass Section", "6d0101e8-a344-469d-a427-cd968376cfa1", Xg) \
    X(SlACoS, "Slow Attack Contrabass Section", "487d3c2f-e46d-4a88-9d46-b3d1f00e3c12", Xg) \
    A(SloTrS, "Slow Tremolo Strings", Xg) \
    A(SusStr, "Suspense Strings", Xg) \
    X(FeaStr, "Fear Strings", "80133d3c-52c6-4d58-b71e-967bc39858d5", Xg) \
    X(FeDeSt, "Fear Detuned Strings", "d858d84b-4149-4130-a507-8c1c56d5e9d0", Xg) \
    X(ApoStr, "Apocalypse Strings", "eecc3674-2be9-4af5-b504-11db988efd95", Xg) \
    X(BrTrSt, "Bright Tremolo Strings", "56944737-c59f-4d33-9a28-028f72106768", Xg) \
    X(PizOct, "Pizzicato Octave", "3ef10715-b102-4bbe-bf1b-3618e58eb204", Xg) \
    X(Sleep, "Sleep", "8adf7c46-9b5b-4640-8eb1-700a310c8e5b", Xg) \
    X(Colleg, "Collegno", "de07f509-3f6a-44cc-b9bc-623325a21427", Xg) \
    A(YanChn, "Yang Chin", Xg) \
    X(ElecHa, "Electric Harp", "1c7fdcfe-1c00-490a-874f-04065195aefc", Xg) \
    X(VioHrp, "Violin Harp", "80ba5898-b5fb-4d48-a168-b1f429fa5ee8", Xg) \
    X(ViHaDe, "Violin Harp Detuned", "4a28b6ff-4208-41c4-908b-5e761d2ae0aa", Xg) \
    X(RolHit, "Roll & Hit", "d64153aa-61e9-4a61-8e4b-7a08bfbb64d4", Xg) \
    X(SteStr, "Stereo Strings", "2411a469-72b2-43e9-9bca-a8398bdf256b", Xg) \
    X(SloStr, "Slow Strings", "5c0a3277-20d1-47df-b3dd-6a8bab798a28", Xg) \
    X(SfoStr, "Sforzando Strings", "d43c492f-0a53-4d74-bc54-39a36cca7861", Xg) \
    X(ArcStr, "Arco Strings", "f8c868f3-fa4e-49b7-ad14-0f7076b2519e", Xg) \
    X(Str60s, "60's Strings", "4ac65c26-9b2a-4910-b171-c305a3d279fe", Xg) \
    X(OrcStr, "Orchestra Strings", "d8b49454-4501-41e0-b5a3-302534a56ff2", Xg) \
    X(OrcSt2, "Orchestra Strings 2", "9779ca79-222b-47ab-8bfe-49e1518d04ad", Xg) \
    A(TreOrc, "Tremolo Orchestra", Xg) \
    X(VeloSt, "Velocity Strings", "d8dd23a1-6794-48a1-98ac-6c87feaf58b5", Xg) \
    X(LenStr, "Lento Strings", "5ba04e6b-6081-4b03-998a-f05bbc626c3d", Xg) \
    X(SupStr, "Super Strings", "4258195d-8e21-4bdf-b9cb-2aa0d0babf9a", Xg) \
    X(SuStSt, "Super Strings Stereo", "f3dff571-5f00-44d7-91b7-6de0d6a2d584", Xg) \
    X(TriStr, "Triste Strings", "aa6c9d9f-956f-49ed-a378-f95f5ee2dfe5", Xg) \
    X(BasStr, "Basso Strings", "e9e8b342-a21b-41d5-832d-2dc545b3d01f", Xg) \
    X(StHiSt, "Staccato High Strings", "5204fbb8-0349-4c2a-b16c-4e80a037d073", Xg) \
    X(StLoSt, "Staccato Low Strings", "d27334b6-2f90-4fb5-add7-84481ecc8ef4", Xg) \
    X(HalStr, "Hall Strings", "05f2f2ea-4050-4234-be80-739d682aeeb7", Xg) \
    X(StFrHo, "Strings + French Horn", "6b3b3596-316c-4fe7-a856-a5b8d9796e05", Xg) \
    X(SolStr, "Solid Strings", "40e5ae27-96ec-4265-b56b-f47fc1f23c6c", Xg) \
    X(SweStr, "Swell Strings", "9ecc6b36-7ffa-4fcc-890b-1dba64e02540", Xg) \
    X(StBrSe, "Strings + Brass Section", "37cc39a4-78d7-4c19-84d6-78db691ecc01", Xg) \
    X(OctSt3, "3 Octave Strings", "bedf0bc3-74a1-4d6d-8af8-c50806c35f9b", Xg) \
    X(ParSt5, "5 Part Strings", "051b7c0c-2717-4bc1-8668-2f3a66fc2f6d", Xg) \
    X(StSlSt, "Stereo Slow Strings", "a6cc86c0-0739-42d2-a591-ff18bb5696e3", Xg) \
    A(LegStr, "Legato Strings", Xg) \
    A(WarStr, "Warm Strings", Xg) \
    X(KinStr, "Kingdom Strings", "b615c4d5-560a-4bb5-8c30-c81a8f37f04a", Xg) \
    X(Str70s, "70's Strings", "5f5798e8-c40f-46e3-a8bf-62a8e1a77614", Xg) \
    X(StrEn3, "String Ensemble 3", "97223ebf-3c56-4f65-8746-26e09b389e0f", Xg) \
    X(Memory, "Memory", "cb6f4c03-27ef-41d4-83f5-b816843e5ed4", Xg) \
    X(Zephyr, "Zephyr", "2dd80c37-3216-490d-974c-59ef2255703f", Xg) \
    X(ResStr, "Resonant Strings", "1f794e17-8873-4445-b537-454bd32e3542", Xg) \
    A(SynSt3, "Synth Strings 3", Xg) \
    X(Monarc, "Monarchy", "6e41ff93-4684-418a-b688-ace240bc699d", Xg) \
    X(GraPad, "Grand Pad", "afd7e612-1637-4aa1-a15d-8a7d428ddef1", Xg) \
    X(SweeSt, "Sweep Strings", "86a4e3d2-b7e8-4250-9bc5-ec88958ccb73", Xg) \
    X(SwStOc, "Sweep Strings Octave", "cadad7b3-deb7-49cd-b726-d124d22a48c1", Xg) \
    A(SynSt4, "Synth Strings 4", Xg) \
    A(SynSt5, "Synth Strings 5", Xg) \
    X(Solitu, "Solitude", "3dcf237d-8067-4e18-acf6-44d9b1b49f5d", Xg) \
    X(Fate, "Fate", "e7896c03-5a36-49fd-bf55-47237396288d", Xg) \
    X(Thuliu, "Thulium", "9d36ccc8-6c9f-4616-96fd-4d05ca03407f", Xg) \
    X(Brook, "Brook", "28b8176f-45de-4c6f-b918-5db0170d2d52", Xg) \
    X(BroSte, "Brook Stereo", "7c66c649-dc7b-4e39-82f8-bacf7fb66acf", Xg) \
    X(OlSySt, "Old Syhth Strings", "a45119a3-f424-4be7-b121-30b4c9ca3208", Xg) \
    X(TraWin, "Trade Wind", "be584deb-62d5-4793-b00b-1d5d54a7f825", Xg) \
    X(WorHol, "Worm Hole", "4f68d834-2d94-4912-89cb-bd6e45376052", Xg) \
    X(Hope, "Hope", "5c5f80cd-c10f-471c-b167-2abd6ebdd334", Xg) \
    X(Virgo, "Virgo", "69a9581e-7484-4e5f-bb12-fbe37c1229d8", Xg) \
    X(Platin, "Platinum", "e16b3c47-2346-4142-81a1-1f3776d51462", Xg) \
    X(OctPWM, "Octave PWM", "cd1d7944-40fa-4c04-a74f-6a9ab7bc7d60", Xg) \
    X(Taurus, "Taurus", "1d7c5d84-7a23-4112-aa55-339ce4d87dc4", Xg) \
    X(Frost, "Frost", "5f274f04-29d0-46fb-8b6c-b11239c683e2", Xg) \
    X(Leo, "Leo", "346a6f58-8bb3-4534-9aa4-fdb5e49a1ca8", Xg) \
    X(SolPle, "Solar Plexus", "b4163177-c557-4974-be25-3dc74a8c8e8a", Xg) \
    X(SunRis, "Sun Rise", "b22d639e-5014-4f58-ac26-e47ba9b42976", Xg) \
    X(SteCho, "Stereo Choir", "dad88065-50ac-46b9-bf86-37b1f90a46ed", Xg) \
    A(ChAah2, "Choir Aahs 2", Xg) \
    X(MellCh, "Mellow Choir", "0d772619-7ae8-43ab-8956-a3897beb0fd2", Xg) \
    X(Gasp, "Gasp", "636e666c-4c13-45d4-95cc-ce95a3a01598", Xg) \
    A(ChrStr, "Choir Strings", Xg) \
    X(DeaSea, "Dead Sea", "c04f97f3-278c-4eef-9a4e-543977da1697", Xg) \
    X(StChAa, "Strings & Choir Aahs", "44ff6ba2-30ea-43fa-a30f-4cb954043415", Xg) \
    X(MaChAa, "Male Choir Aahs", "4cd08bcd-4311-430e-bd54-78b7d0dacff7", Xg) \
    X(Scroll, "Scroll", "073dd626-b947-4f76-a895-b41d70f2c097", Xg) \
    X(ScrPlu, "Scroll Plus", "5cfe98a6-07db-46e0-989c-8aa5d944218d", Xg) \
    X(AahSte, "Aah Stereo", "1def49bb-8600-429b-af43-50037bc8f67c", Xg) \
    X(AahMix, "Aah Mix", "9b2eece6-0d5b-4cc9-9d24-67bb4e911349", Xg) \
    X(AaWiOr, "Aah with Orchestra", "0e1e484c-60b5-4549-8541-115b69627ad1", Xg) \
    X(VoiDoo, "Voice Doo", "2877e8f8-8c93-4a35-b74f-24a8a521ecf6", Xg) \
    X(Hmn, "Hmn", "bf202d9b-3e1d-4470-80a6-26088329dd2f", Xg) \
    X(WhiCho, "Whirl Choir", "878b9b4c-81ad-4d03-a55d-f8f3f7c70a4a", Xg) \
    X(OohSte, "Ooh Stereo", "27526aa8-9d92-46b3-8d24-c52caeaee02d", Xg) \
    X(VoiHum, "Voice Humming", "bfe83d61-5349-4fa1-bfc6-05816cf87bc4", Xg) \
    A(SynVc2, "Synth Voice 2", Xg) \
    X(Choral, "Choral", "45aae114-a110-4933-8ecc-809a0ddc2708", Xg) \
    A(AnaVoi, "Analog Voice", Xg) \
    X(Aspira, "Aspirate", "b4d3eea7-08e2-4cba-8cd9-b0eaa358dc17", Xg) \
    X(AspDet, "Aspirate Detuned", "78e326d8-a424-4a51-af12-3c49c6d5ddbd", Xg) \
    X(Facula, "Facula", "1bb09ead-eca0-4dd8-9336-31b269dee65c", Xg) \
    X(LoFiHi, "Lo-Fi Hit", "8e1a2cd3-3ccd-4eac-b21a-9cce166266a0", Xg) \
    X(OrcHi2, "Orchestra Hit 2", "f94ae22a-3755-4576-a78e-986585e8d77b", Xg) \
    X(Throne, "Throne", "499d9b57-69c9-4d71-87f1-ff58cdf8f60c", Xg) \
    X(Impact, "Impact", "d8bd53bc-27d3-455f-9dd7-f4ecd14e5fb5", Xg) \
    X(BrasSt, "Brass Stab", "0660ea8a-7497-43f5-b51b-e124dda10618", Xg) \
    A(DouHit, "Double Hit", Xg) \
    X(BrSt80, "Brass Stab 80", "634e00f5-00e6-490d-b80b-88de57b8fc9c", Xg) \
    A(BasHit, "Bass Hit", Xg) \
    A(BasHtP, "Bass Hit Plus", Xg) \
    A(Hit6th, "6th Hit", Xg) \
    X(HiPl6t, "6th Hit Plus", "4144dc4a-22a9-4df1-aeb8-1708e046056e", Xg) \
    A(EurHit, "Euro Hit", Xg) \
    X(EuHiPl, "Euro Hit Plus", "1a871673-3a27-4479-9071-98d44d635b03", Xg) \
    X(Blowou, "Blowout", "7e11945d-6c00-4e5d-8a8c-fc54365a02d0", Xg) \
    X(Tricer, "Triceratops", "6dd17f66-543f-4082-80cf-538a6da3b5cf", Xg) \
    A(Trump2, "Trumpet 2", Xg) \
    A(BrTrpt, "Bright Trumpet", Xg) \
    A(WarTru, "Warm Trumpet", Xg) \
    A(DarTru, "Dark Trumpet", Xg) \
    A(DkTrSf, "Dark Trumpet Soft", Xg) \
    X(SofTru, "Soft Trumpet", "f2a1529f-220b-4dcd-b7b9-2d3426f07f34", Xg) \
    X(Blow, "Blow", "1bcf096a-bd2c-4fe9-8b38-f1012b54f236", Xg) \
    X(BloDou, "Blow Double", "7184e592-1e33-4dcc-ba95-151b442e43f2", Xg) \
    X(Trum4t, "4th Trumpet", "f4f08a31-e2ba-4675-8b06-0251357e36ef", Xg) \
    A(SynTru, "Synth Trumpet", Xg) \
    X(SweTru, "Sweet Trumpet", "88de9a34-67e3-4cd2-bcd1-726b0eb7bae7", Xg) \
    X(MeSwTr, "Mewllow Sweet Trumpet", "5e868ce9-16bd-4276-bb5a-4f8ee270623c", Xg) \
    X(NorTru, "Normal Trumpets", "6b789652-b644-4a50-8594-266258781fca", Xg) \
    X(BriTru, "Brilliant Trumpet", "2f260dbb-010e-4823-b978-b34639cf077b", Xg) \
    X(Fanfar, "Fanfare", "93dc4dd2-c6d7-4565-ab99-d251aa97a1a3", Xg) \
    A(FluHor, "Flugel Horn", Xg) \
    X(Cornet, "Cornet", "a5fc74ca-e361-4da6-976f-e203f5e21e9d", Xg) \
    A(Tromb2, "Trombone 2", Xg) \
    A(BrTrbn, "Bright Trombone", Xg) \
    X(MelTro, "Mellow Trombone", "62d6be36-e6f1-421e-879f-94d013b837fc", Xg) \
    X(JJJ, "JJJ", "06ee3ec7-f717-4b3f-8d02-0cfbbecf951b", Xg) \
    X(BriTro, "Brilliant Trombone", "e6190b1a-74ee-46d3-a342-d481960528b7", Xg) \
    X(HaAtTr, "Hard Attack Trombone", "146e1c41-e98b-4131-b84d-152002602247", Xg) \
    X(BrBaTr, "Bright Bass Trombone", "44b88bbc-7048-4804-a513-e41c2cfb8ad8", Xg) \
    X(HaAtBT, "Hard Attack Bass Trombone", "f63d5e28-0154-4c30-bc90-0dc95db227e0", Xg) \
    A(Tuba2, "Tuba 2", Xg) \
    X(HaAtTu, "Hard Attack Tuba", "3b58a3aa-2f66-4ed2-8f44-71b6441b9b41", Xg) \
    X(SlAtTu, "Slow Attack Tuba", "1ec6b4d9-85c7-4360-9c09-2086f3e605a8", Xg) \
    A(Euphon, "Euphonium", Xg) \
    X(Backya, "Backyard", "6faa55ae-7e5a-4730-bf34-dc6c1ffe426e", Xg) \
    A(MutTr2, "Muted Trumpet 2", Xg) \
    X(Backst, "Backstairs", "890b1df9-667a-485d-9c43-60eb3847153f", Xg) \
    X(FrHoSo, "French Horn Solo", "3a00e1d6-648a-441a-94fd-aade85b05dc7", Xg) \
    A(FreHo2, "French Horn 2", Xg) \
    X(HornOr, "Horn Orchestra", "8bca94f6-3ff9-4ade-9d2f-abd0a793e44b", Xg) \
    A(SynHor, "Synth Horn", Xg) \
    X(HorOr2, "Horn Orchestra 2", "a8058d8f-f1dd-4212-b522-76470e3df70d", Xg) \
    X(BrFrHo, "Bright French Horn", "37840e0f-9171-4617-91f7-cffc08d6ea90", Xg) \
    X(HaAtFH, "Hard Attack French Horn", "3ee478c2-6cc7-4bc7-9ed7-afaeffae19ab", Xg) \
    X(SteBrS, "Stereo Brass Section", "8399774c-884f-4806-b4a6-3b7fe1b93f20", Xg) \
    X(SfoBra, "Sforzando Brass", "f472d46b-d85a-49ee-ad17-f186ff62f521", Xg) \
    X(MilBra, "Mild Brass", "86d7fb40-405e-4f66-9fcf-03d51969ba2a", Xg) \
    X(TrTrSe, "Trumpet & Trombone Section", "55540ab3-bc1b-44ec-9c13-7ec6718bb5d0", Xg) \
    X(TrTrS2, "Trumpet & Trombone Section 2", "9d4344da-f1b6-4b38-9192-f1f35df04753", Xg) \
    A(BraFal, "Brass Fall", Xg) \
    X(BraSe2, "Brass Section 2", "a257531e-b73d-421a-adc5-25cc064f9c6b", Xg) \
    X(HigBra, "High Brass", "8290500e-2f71-4f22-9627-83a79a9cc1e1", Xg) \
    X(MelBra, "Mellow Brass", "1abc093d-273d-4ec6-b405-3ac0e5083361", Xg) \
    X(Bund, "Bund", "72588dc2-fbf8-435c-9714-aefd0317b971", Xg) \
    X(FakHor, "Fake Horns", "b52a9d0f-e445-462a-944a-d3a877ce39ba", Xg) \
    X(FaHoOc, "Fake Horns Octave", "6f748aec-c47c-4587-80e0-ac915e072459", Xg) \
    X(SupBra, "Super Brass", "b3e1974c-96bc-4c50-b931-ca25dffb68df", Xg) \
    X(SuBrCu, "Super Brass Cut", "a3834933-3a28-4500-818f-e0d18e160df4", Xg) \
    X(SuBrBl, "Super Brass Blown", "92a001c2-6aaa-48ce-a5ea-26575a82af1b", Xg) \
    X(PowSfo, "Powered Sforzando", "58d5e36a-641f-4df8-b0f4-b1283ccec310", Xg) \
    X(PoSfBr, "Powered Sforzando Bright", "8426dbb3-ed1c-4b94-9d7f-e333ee334674", Xg) \
    X(AltTru, "Alto & Trumpet", "f635f316-86c9-4487-953e-5d154bd6147d", Xg) \
    X(TenTru, "Tenor & Trumpet", "cab6d31a-8fc2-4e19-adff-d1fdcd78bfde", Xg) \
    X(BraBro, "Brass Brothers", "38a7a345-4759-4927-9d6f-8120f138b03b", Xg) \
    X(VagBro, "Vague Brothers", "e81f0bb0-4efc-4563-baa4-b565ee8491a4", Xg) \
    X(BraSe3, "Brass Section 3", "6e0ef1a4-2404-494a-856c-2892b840f608", Xg) \
    X(SfoBr2, "Sforzando Brass 2", "661673c4-7742-47a8-b697-94b17ad0b990", Xg) \
    A(OctBra, "Octave Brass", Xg) \
    X(Alps, "Alps", "b6d999c1-bc84-491f-8752-76ce664d1532", Xg) \
    X(SyBrEn, "Symphonic Brass Ensemble", "e2e71311-82e3-425a-9643-19151b00c19c", Xg) \
    X(Phoeni, "Phoenix", "467bcfc9-833b-4dcc-a9d4-e64afdaa1090", Xg) \
    X(QuaBra, "Quack Brass", "482cf919-5534-4a08-a788-1f00bc06ae5a", Xg) \
    X(ReSyBr, "Resonant Synth Brass", "a9280970-78c6-44ec-9418-613c946d790a", Xg) \
    A(SynBr3, "Synth Brass 3", Xg) \
    X(AnaSfo, "Analog Sforzando", "716514f6-bfe7-4d8d-b10c-34df7459a121", Xg) \
    A(JumBrs, "Jump Brass", Xg) \
    X(SyBrSO, "Synth Brass with Sub Oscillator", "6183843c-12fc-4b80-9083-3e5e899a294c", Xg) \
    X(AnVeB1, "Analog Velocity Brass 1", "6f360c69-8959-42b3-acb1-47ad75636351", Xg) \
    X(AnaBr1, "Analog Brass 1", "54e73cde-7b4b-4827-b0e4-43a4c31747ab", Xg) \
    X(SynThe, "Synth Then", "faa10e15-81d1-4ca2-a73e-04d3978f70ab", Xg) \
    A(SyncBr, "Sync Brass", Xg) \
    X(SyBrSt, "Sync Brass Stereo", "cdb0ae66-1bd5-4d45-8339-ab175c47ed27", Xg) \
    X(AnaHo1, "Analog Horns 1", "2277a2a4-1ac0-4984-bb24-7f6a710a0605", Xg) \
    X(AnaHo2, "Analog Horns 2", "7a75fa6c-3bee-4abb-95c8-88df0ccb588c", Xg) \
    X(AnHoOc, "Analog Horns Octave", "ba832536-939c-4e16-90c0-327afb74e6eb", Xg) \
    X(SaBrPo, "Sawtooth Brass Powered", "1943cd53-3e82-4663-b58b-69ac5feb2f71", Xg) \
    A(SofBra, "Soft Brass", Xg) \
    X(PolBra, "Poly Brass", "d7d4d144-8fd4-4b64-8d04-e75e74ae8b22", Xg) \
    A(SynBr4, "Synth Brass 4", Xg) \
    X(ChoBra, "Choir Brass", "e9e42fba-10d7-4326-9e25-61d2c7920566", Xg) \
    X(AnHoRi, "Analog Horns Rich", "d981d688-41fa-4a99-abdd-443e543367bc", Xg) \
    X(AnVeB2, "Analog Velocity Brass 2", "d850a387-8812-442f-b98d-a0d6b5446c37", Xg) \
    X(AnaBr2, "Analog Brass 2", "b3d0a676-b3f0-45c5-810c-03688ed3684b", Xg) \
    X(SofCut, "Soft Cut", "f20f25f5-febe-4701-99aa-d63a8749c3d7", Xg) \
    X(AnHoSo, "Analog Horns Soft", "ee3da3ce-d14d-407b-8489-8e7acae83e16", Xg) \
    X(VaSoSa, "Vague Soprano Sax", "d828aad0-4fbe-4893-8795-059e6529e489", Xg) \
    X(Medita, "Meditation", "cc8f0661-122a-4414-942e-948498301cf9", Xg) \
    X(MedRes, "Meditation Resonant", "0a766565-c04d-4109-8bdf-32438a6d62b9", Xg) \
    X(AlSaLe, "Alto Sax Legato", "8f4ecd72-ec26-4389-93ac-3759a300b692", Xg) \
    A(SaxSec, "Sax Section", Xg) \
    X(HyAlSa, "Hyper Alto Sax", "7b40e7e8-7d8e-49af-bb85-c4c0987cc3a2", Xg) \
    X(AlSaPo, "Alto Sax Powered", "50ec72d1-be6f-4338-a7c6-79def7b56084", Xg) \
    X(FakAlt, "Fake Alto", "6e2e0962-9662-448d-849c-96d70a96d345", Xg) \
    X(FaAlPl, "Fake Alto Plus", "3fd518ad-9ecb-4bd5-801d-9347298cd43a", Xg) \
    X(FaAlDe, "Fake Alto Detuned", "60d0003b-a5db-413e-bb3d-f9a2b6cf5c9a", Xg) \
    X(BrTnS, "Breathy Tenor Sax", "e749666f-9248-4736-a95f-be89ff7e1e0f", Xg) \
    X(SoTeSa, "Soft Tenor Sax", "9f60c6c7-4f3f-451f-a670-6a4949eeb305", Xg) \
    X(TenSa2, "Tenor Sax 2", "4923709c-92d3-4946-b23c-552ba10d6aa7", Xg) \
    X(SupTen, "Super Tenor", "4b9baacf-b798-4ab4-99f3-7bc1ea64b0ef", Xg) \
    X(SuTePl, "Super Tenor Plus", "dde72b29-a961-4062-b47d-11425f60e90b", Xg) \
    X(SuTeSt, "Super Tenor Stereo", "02355d1b-1d3f-4410-a74c-d1a595a121cc", Xg) \
    X(TenAlt, "Tenor & Alto", "9b88660b-9d4f-436e-b18b-37cab898a4f2", Xg) \
    X(Heinz, "Heinz", "e483fcea-4d5f-4f49-a80a-e252d369e890", Xg) \
    X(HeiUni, "Heinz Unison", "626106eb-4425-4350-bd69-5fb61133e29d", Xg) \
    A(OboExp, "Oboe Expressive", Xg) \
    X(SyntCl, "Synth & Clarinet", "1630683c-e348-47bb-93a6-3dac545208ce", Xg) \
    X(BasCla, "Bass Clarinet", "c6178d41-8cf0-438b-a8c9-bde6964859ec", Xg) \
    X(BangDi, "Bang Di", "a726ccbd-d975-4cf3-95a8-7eb8ba545d1f", Xg) \
    X(NeaBre, "Neat Breath", "9e02f0e4-7ebf-4273-a54d-161877e2ea16", Xg) \
    X(Boehm, "Boehm", "4ee65432-21ad-49f2-b67e-b5a7042657bc", Xg) \
    X(BoeBre, "Boehm Breathy", "3c8b6ca7-0cc7-427f-a02b-74e8cc6afec7", Xg) \
    X(Pastor, "Pastorale", "d02f832d-359d-4369-b6ba-f18f4f4c5b1d", Xg) \
    X(Shephe, "Shepherd", "67c0f547-da05-4046-a313-8474b8a229d4", Xg) \
    X(QuDi, "Qu Di", "d5d7d63c-d6ce-494c-946a-d3eff05c0b07", Xg) \
    X(Piplit, "Piplith", "1782dccb-c11d-4b8e-9f3d-3f8358d45aae", Xg) \
    X(Home, "Home", "fbdd6146-9f15-4bf7-b177-db28d25c8908", Xg) \
    X(PanFl2, "Pan Flute 2", "46cada5f-f30b-4303-b6ad-281b5830b00f", Xg) \
    X(Meadow, "Meadow", "09d0dfd0-6143-407d-b72f-868466fb1c9b", Xg) \
    A(Kawala, "Kawala", Xg) \
    X(BotLeg, "Bottle Legato", "ad7ba3ca-a2a7-4fe3-a9b5-fee97e1612df", Xg) \
    X(Reveri, "Reverie", "8e2e0135-95d7-454e-9014-61599251a526", Xg) \
    X(Opalin, "Opalina", "65f2d0da-268c-429c-bf98-2d509c631829", Xg) \
    X(SquLe2, "Square Lead 2", "4755bcef-1c38-4be5-8ab5-ffd6a71c8c7a", Xg) \
    A(LMSqua, "LM Square", Xg) \
    X(Hollow, "Hollow", "03e20d11-d966-4227-9da1-6507356be326", Xg) \
    X(Shroud, "Shroud", "2921e24e-34e5-4467-8dc8-c4ee0ad71f13", Xg) \
    X(Oscil2, "2 Oscillators", "f0d5f9ac-7886-47a0-8381-930410d853ca", Xg) \
    X(Mellow, "Mellow", "c3191096-2927-47f8-b467-898b7dc7da00", Xg) \
    X(SolSin, "Solo Sine", "235b5c2e-5641-4a88-8c10-adbf0c7ce860", Xg) \
    A(SinLea, "Sine Lead", Xg) \
    A(PulLea, "Pulse Lead", Xg) \
    X(SynLea, "Sync Lead", "b7b24faf-1a83-4f18-9de9-9e7ab855d722", Xg) \
    X(ForOsc, "Forced Oscillation", "c37f7659-042c-4720-8845-b9f474187727", Xg) \
    X(Accent, "Accent", "e0b22995-19e6-4d4c-a864-61330d2bc1e1", Xg) \
    X(Brick, "Brick", "35de7ff6-b3d6-4cb0-aa08-fef51aba295a", Xg) \
    X(Alum, "Alum", "065b5d50-dac8-4e95-bd36-89e4a2a9c4a4", Xg) \
    X(Query, "Query", "1e1e1b49-7868-441f-a8f6-4c74686fbd30", Xg) \
    X(FMSlSw, "FM Slow Sweep", "275ee3fb-9002-4777-aed1-54551ab20c6a", Xg) \
    X(SyLeDo, "Sync Lead Double", "e7fca6eb-403d-449b-bb92-e67359bf3361", Xg) \
    X(Curse, "Curse", "66fd8f54-7947-4894-910a-76f5eba557b2", Xg) \
    X(OctBee, "Octave Beep", "2e4c5d42-1c82-4a38-9ff8-0af2677c0363", Xg) \
    X(SinLe2, "Sine Lead 2", "ce2fe24c-0c0e-44b7-aaf1-a853f6ada92b", Xg) \
    X(SquLe3, "Square Lead 3", "0739cc8e-0a0e-4763-9e73-253a6351f2fb", Xg) \
    X(SquLe4, "Square Lead 4", "97635b22-e857-4ada-952f-34c1ee726810", Xg) \
    X(SawLe2, "Sawtooth Lead 2", "18758f2d-8d52-403b-b2c6-ec38a79f1b99", Xg) \
    X(ThiSaw, "Thick Sawtooth", "fc256b81-2124-496c-8ee0-f0d0623a8492", Xg) \
    X(DynSaw, "Dynamic Sawtooth", "8c8e6423-6bae-4d87-9916-71dd84f9bc5b", Xg) \
    X(DigSaw, "Digital Sawtooth", "34e604fe-0855-41d8-ad9e-84dbc3942ca7", Xg) \
    A(BigLea, "Big Lead", Xg) \
    X(HeaSyn, "Heavy Synth", "c62b6042-e628-4cc4-b8ec-a0643f50a18d", Xg) \
    A(WasSyn, "Waspy Synth", Xg) \
    X(Mondo, "Mondo", "e401ec9d-ff64-4296-a463-5250a4a195b9", Xg) \
    X(RezSaw, "Rezzy Sawtooth", "912833aa-fcd6-43b4-ab39-0dbcb580d2d3", Xg) \
    X(DouSaw, "Double Sawtooth", "66b77348-7999-43d3-85c7-fcca8c64b0f0", Xg) \
    X(ToyLea, "Toy Lead", "444d5bf5-9f33-4349-a0dc-545fb126b47f", Xg) \
    X(DimSaw, "Dim Sawtooth", "c5df4f6b-6d72-4ddf-a74a-434fb2720a52", Xg) \
    X(PulsSa, "Pulse Sawtooth", "9350080b-4c9e-4401-8c06-0680cc8fcb6e", Xg) \
    X(DrLead, "Dr. Lead", "154f3ec0-14c7-456e-b8f8-dc32eaad45dd", Xg) \
    X(VeloLe, "Velocity Lead", "95c22cc8-ea15-4d66-97a1-ae5782f8461a", Xg) \
    X(Digger, "Digger", "7c5ef95a-38ef-495a-8e54-cfbdfc185313", Xg) \
    X(Dunce, "Dunce", "94c00074-be76-431d-a1b3-ce12bae43ee1", Xg) \
    X(BraSaw, "Brass Sawtooth", "e4084b69-32eb-45e5-b564-78a19e05dec8", Xg) \
    X(SawRiv, "Sawtooth River", "5be54afc-f727-4de8-bc35-e6d1110229d9", Xg) \
    X(BrPuDo, "Brass Pulse Double", "ff11e3e3-f603-436d-b88e-ce8570896e03", Xg) \
    X(SawTru, "Sawtooth Trumpet", "c88f11de-8005-4e3f-914c-fc76daada098", Xg) \
    X(Hue, "Hue", "e176fd35-6fc4-43b3-9611-075a0cd2050e", Xg) \
    X(StrSaw, "Straight Sawtooth", "4324567d-e0cc-44e2-aedc-414cf4bd6c0f", Xg) \
    X(StrPul, "Straight Pulse", "295bb38f-817d-4915-a73a-7da43f11ed57", Xg) \
    X(Pwmani, "PWMania", "65644e39-c9b4-4ba8-afc9-d648dcc98e12", Xg) \
    X(ModSaw, "Mod Saw", "8216e266-f7dc-4b72-bbaa-7b4180790a2b", Xg) \
    X(Toad, "Toad", "12313938-c373-4d4a-ab80-c188c4c0101a", Xg) \
    X(FatOct, "Fat Octave", "395b5365-1dbd-4d8c-a9e6-230ae1b47871", Xg) \
    X(Overdo, "Overdose", "58dc9ecd-5a9f-445f-93e9-14f24b3607d8", Xg) \
    X(PWMDec, "PWM Decay", "e82f4a62-1570-4bcf-8661-d1cfdbcfb42e", Xg) \
    X(SawDec, "Saw Decay", "9212c990-0995-4abe-9adc-7804d8ee48c4", Xg) \
    A(FatSwL, "Fat Saw Lead", Xg) \
    X(DucLea, "Duck Lead", "2c838c6f-addd-4a20-8410-bf948672dd92", Xg) \
    X(BooSaw, "Boost Saw", "4692c9f9-3ffd-4d44-9461-105e9e58367b", Xg) \
    X(MrSaw, "Mr. Saw", "626b3dce-cefa-4483-bd00-6694ca29b35d", Xg) \
    X(ThSaLe, "Thin Saw Lead", "db37cbf5-f1a1-4ecb-b68e-42c51424258f", Xg) \
    X(MouSaw, "Mouth Saw", "81cbbf1f-4f9b-400b-be90-cb929e5fc482", Xg) \
    X(DrLea2, "Dr. Lead 2", "c99790e1-aa67-42c9-8033-186784ed41ce", Xg) \
    X(SawUni, "Saw Unison", "29ee48c5-4ae6-4a50-ab50-b4bd15a1ee8b", Xg) \
    A(OctSwL, "Octave Saw Lead", Xg) \
    X(SeSaw1, "Sequenced Saw 1", "b2102d91-16e4-44fd-90f4-be5342ac3916", Xg) \
    X(SeSaw2, "Sequenced Saw 2", "181a7d1c-008e-4572-adf2-cdd20424beb1", Xg) \
    X(SiSaLe, "Simple Saw Lead", "4c6f3bae-66e8-4c72-8177-02f59e75bb86", Xg) \
    X(SeqAna, "Sequenced Analog", "2b1bcc41-676d-4e72-9427-5c79630bb743", Xg) \
    X(Novice, "Novice", "de173ab3-2c4a-46ef-aa97-7ee65dbb1c82", Xg) \
    A(VenSyn, "Vent Synth", Xg) \
    X(PurLea, "Pure Lead", "355132e7-77c3-401e-9b68-e074d273233a", Xg) \
    X(ElePri, "Electro Primitive", "6ff4a1bd-4b97-4c01-b52c-059ea8b15f0e", Xg) \
    X(SalLea, "Salt Lead", "43cd74a3-7181-4c91-8342-84569b657291", Xg) \
    X(Rubby, "Rubby", "1e6a4b95-9a21-45a2-b734-90d459dd18b9", Xg) \
    X(HardSy, "Hard Sync", "3a8baf68-0778-43c1-a539-e1b3bd978dbf", Xg) \
    X(DistLe, "Distorted Lead", "1e6c9731-675c-4d65-b970-123dbc2c6e1f", Xg) \
    A(WirLea, "Wire Lead", Xg) \
    X(SynPlu, "Synth Pluck", "603bb3a0-9513-4fc6-8aa9-a1fa884b7e87", Xg) \
    X(ThSyLe, "The Sync Lead", "0098957b-fdb7-4d17-bcd8-dc13e8cbdac5", Xg) \
    X(SynAah, "Synth Aahs", "71ce6c13-7822-4448-ae3a-50a86887a4ba", Xg) \
    A(VoxLea, "Vox Lead", Xg) \
    X(BreLay, "Breathy Layer", "897adf84-7e51-45eb-8d39-44393fca1523", Xg) \
    X(Cyphe1, "Cypher 1", "400786b1-390d-43d4-9542-d2dbddcceb68", Xg) \
    X(Cyphe2, "Cypher 2", "66b73164-81bd-44d9-9f61-9d521646203f", Xg) \
    X(Cyphe3, "Cypher 3", "d67327d1-c9bd-4670-b362-f6b211075c3a", Xg) \
    X(SupCyp, "Super Cypher", "27e19762-8e1a-4038-8407-b65075f30160", Xg) \
    X(FiLeSo, "Fifths Lead Soft", "644fc9f8-adcc-48ab-91ff-af52a06d450a", Xg) \
    X(BiFive, "Big Five", "d848b62d-bdda-4b25-8d13-a9939cfa32d2", Xg) \
    X(BigLow, "Big & Low", "ff2cae92-960a-451b-a8ab-54cf014537ff", Xg) \
    A(FatPrk, "Fat & Perky", Xg) \
    X(SofWhi, "Soft Whirl", "dec0a79e-0e94-4168-9931-13c3d6d54a82", Xg) \
    X(Cant, "Cant", "67acda03-aee2-4c96-9fb6-3db923e0d378", Xg) \
    X(Mogul, "Mogul", "2009bfc0-ff7c-40c6-8c36-3f185bd5fa7c", Xg) \
    X(Distan, "Distance", "21087da3-bb6c-440b-8c1b-05f1e02ebbd9", Xg) \
    X(SyncBL, "Sync B&L", "1ef95a33-ae54-416d-b4ec-51d842e427fe", Xg) \
    X(BasLea, "Bass Lead", "d8fed74b-209f-4125-b35b-ab7e44731966", Xg) \
    X(Fantas, "Fantasy", "68d617ef-4dad-4e57-8ef0-4924d1a7e378", Xg) \
    X(Libra, "Libra", "46db08c3-1cfd-45b6-a715-5f4ad3728e44", Xg) \
    X(BelPad, "Bell Pad", "1a98982a-e79f-4058-9437-2ebb229f4f8d", Xg) \
    X(ThiPad, "Thick Pad", "3ff4782b-db3e-4661-9f76-74e373d71f3a", Xg) \
    X(SofPad, "Soft Pad", "27096896-86d3-4fb3-87bf-e4c1c59d855e", Xg) \
    A(SinPad, "Sine Pad", Xg) \
    X(Vishnu, "Vishnu", "c62648bb-1a5e-4315-93b3-dfe31ac31509", Xg) \
    A(HornPd, "Horn Pad", Xg) \
    X(RotaSt, "Rotary Strings", "edb41913-6e50-4499-baf0-a54f90893530", Xg) \
    X(LiPad1, "Light Pad", "57a24716-0aef-43db-b832-30fb5b80f268", Xg) \
    X(PoPa80, "Poly Pad 80", "f455e8e7-8c60-4f83-999a-eca4cab227f8", Xg) \
    X(CliPad, "Click Pad", "324877aa-78d5-43c5-9ae0-14e38795ec23", Xg) \
    X(AnaPad, "Analog Pad", "391c1a89-4ae4-4859-959c-082a196f2c49", Xg) \
    X(SquPad, "Square Pad", "83634572-ccf3-4810-a085-cf7cf6576c9b", Xg) \
    X(SnoPad, "Snow Pad", "b3f699ec-38d3-4d59-9c13-05f24ba066ec", Xg) \
    X(Pixie, "Pixie", "b906a596-a136-42db-bc07-aa46ffd14802", Xg) \
    X(Pisces, "Pisces", "934a935e-a7ed-441c-a1d4-41e6a2efd954", Xg) \
    X(Spiral, "Spiral", "14148c06-69bf-4908-8f72-782e959d4645", Xg) \
    X(PoSyP2, "Poly Synth Pad 2", "5947ca56-4368-479e-866d-dd1502bcbf4e", Xg) \
    X(PoSyPK, "Poly Synth Pad King", "e8a380c3-822b-4d87-b27b-5d7eb79b0d6c", Xg) \
    X(Heaven, "Heaven", "c0ecaad8-9a94-4af3-90f5-59bda593afa8", Xg) \
    X(LiPad2, "Light Pad", "5e6f8353-bf78-4696-bafa-c5bff5234ff3", Xg) \
    A(Itopia, "Itopia", Xg) \
    X(CCPad, "CC Pad", "71bacdf6-29b0-4353-8f81-75ffb4a35c6d", Xg) \
    X(CosPad, "Cosmic Pad", "a78fba3f-6051-44de-9565-ec980c36642e", Xg) \
    X(AahPad, "Aah Pad", "31fc77b5-612c-42d6-b107-8c832308731c", Xg) \
    X(OohPad, "Ooh Pad", "7c772f67-5208-4fa7-9625-b2f1384fc4f9", Xg) \
    X(OohAah, "Ooh Aah", "36997abb-23f5-4c74-8087-df872586a476", Xg) \
    X(Glacie, "Glacier", "c5c53588-23cc-48b9-a94a-88ab31b95c40", Xg) \
    X(GlaPad, "Glass Pad", "c6fc0c1b-224d-4c53-b9d0-b18769f18504", Xg) \
    X(SquTwa, "Square Twang", "c01a0632-71e9-4562-b776-ea5efebd23e3", Xg) \
    X(SquPa8, "Square Pad 8", "0a7709c8-3d30-4d6f-bcda-2f6c955183ef", Xg) \
    A(TinPad, "Tine Pad", Xg) \
    X(PanPa1, "Pan Pad", "9cadee8a-291d-4a74-9b9c-b72472c1a7a4", Xg) \
    X(Queeve, "Queever", "c25dff89-efd8-4f44-bc31-a6262669cb75", Xg) \
    X(Tiu, "Tiu", "d941cb76-ff70-43d2-b947-bede8a5ea86b", Xg) \
    X(Aries, "Aries", "83722bed-ea27-48a2-a204-ecf0c25e8409", Xg) \
    X(ChoPad, "Chorus Pad", "911ca6e9-7da4-48fc-87cf-19c55bbaf966", Xg) \
    A(Shwimm, "Shwimmer", Xg) \
    A(Conver, "Converge", Xg) \
    A(PolPad, "Polar Pad", Xg) \
    X(Sweepy, "Sweepy", "d799dee8-2fd6-453a-9553-49f3df9fa600", Xg) \
    X(Celesl, "Celestial", "96188ac1-e4b5-410e-94e8-1e03c7149437", Xg) \
    X(Monsoo, "Monsoon", "9f420e70-9a9d-4e38-8ecc-2517d4b67f3d", Xg) \
    X(Io, "Io", "b2df582c-4843-4b5f-abca-67778cddc012", Xg) \
    A(ClaPad, "Clavi Pad", Xg) \
    A(HarRai, "Harmo Rain", Xg) \
    X(AfrWin, "African Wind", "edae1d5b-4993-4b90-8848-27720591ba09", Xg) \
    X(Carib, "Carib", "52ea7dca-77bc-43d9-9983-766a31b3818b", Xg) \
    A(Prolog, "Prologue", Xg) \
    A(Ancest, "Ancestral", Xg) \
    A(Rave, "Rave", Xg) \
    X(Fairy, "Fairy", "1907c5c4-e254-47dc-9dbb-c173ae68a5fa", Xg) \
    X(Hermit, "Hermit", "1e3d90ba-b5b1-4366-82a3-05e380adf62c", Xg) \
    X(SyDrCo, "Synth Drum Comp", "67ad21f8-d5ba-43df-a28d-1a90a965dfb5", Xg) \
    X(Popcor, "Popcorn", "852d5d8c-1015-4b35-ac66-89307bef18e3", Xg) \
    X(TinyBe, "Tiny Bells", "6626e476-6bc5-4023-ad70-5882e8443ef1", Xg) \
    X(RounGl, "Round Glockenspiel", "92d4e04f-fd84-4928-b082-721bf23b80c6", Xg) \
    X(GlocCh, "Glockenspiel Chimes", "aae41275-8cd9-40b8-b265-9c69b6ee03d3", Xg) \
    A(CleBel, "Clear Bells", Xg) \
    X(ChorBe, "Chorus Bells", "90cbe6a9-7d81-4860-bb3f-1b3a99d5ee8d", Xg) \
    A(SynMal, "Synth Mallet", Xg) \
    A(SofCry, "Soft Crystal", Xg) \
    X(LoudGl, "Loud Glockenspiel", "83011f30-e44f-432b-be8b-cee22702cd08", Xg) \
    A(ChrBel, "Christmas Bells", Xg) \
    X(VibrBe, "Vibraphone Bells", "375abbda-6b0b-4f59-8208-0b2b568a1fdb", Xg) \
    X(DigiBe, "Digital Bells", "39fdf3a6-c15c-4721-83b1-c3dcc1bcf625", Xg) \
    A(AirBel, "Air Bells", Xg) \
    A(BelHrp, "Bell Harp", Xg) \
    A(Gameli, "Gamelimba", Xg) \
    A(Bounce, "Bounce", Xg) \
    X(AnalBe, "Analog Bell", "fff7e464-6431-482f-b2fc-220738af8def", Xg) \
    A(WarAtm, "Warm Atmosphere", Xg) \
    X(HollRe, "Hollow Release", "1f5fbb4d-3bea-4fc3-83d8-406edd5cf23b", Xg) \
    X(NyElPi, "Nylon Electric Piano", "864b18e6-b8c3-4269-a7ae-e129c5205f58", Xg) \
    A(NylHrp, "Nylon Harp", Xg) \
    X(HrpVox, "Harp Vox", "5191b9a7-94b4-4f75-9974-9faa66d1701e", Xg) \
    X(AtmPad, "Atmosphere Pad", "8ed63af7-66ba-4eb8-84a0-34357ef02d52", Xg) \
    X(Planet, "Planet", "08299c88-d307-4592-a5cd-a91398607f20", Xg) \
    X(Lyra, "Lyra", "e7e9ab4a-7ad3-42f6-b5c7-185b1ccd753f", Xg) \
    X(Akasak, "Akasaka", "cd342d77-1ed0-45e0-92d0-b94046f56f8e", Xg) \
    X(DigBer, "Digital Bermuda", "baeefefb-7e00-4f9f-b80b-f6da9737c4b7", Xg) \
    X(CloPad, "Cloud Pad", "9627f5d8-aa09-409e-b2eb-9933c0aedbbb", Xg) \
    X(PulsKe, "Pulse Key", "e3dd2d1f-f5e7-4792-b977-50b616b88d5e", Xg) \
    A(NoiPia, "Noise Piano", Xg) \
    X(FanBel, "Fantasy Bells", "f1cd425b-c14a-4a24-ba4d-1e16c59e3ed2", Xg) \
    A(ShiSta, "Shining Star", Xg) \
    X(BriSta, "Bright Stab", "57da65fe-6a0f-414d-85f3-adeb6332aef3", Xg) \
    X(Smokey, "Smokey", "10c6426e-9d5b-4436-9635-3d14a1d551f6", Xg) \
    X(GobSyn, "Goblins Synth", "e6ddea7e-b759-42a3-8ac4-096939f04709", Xg) \
    X(Creepe, "Creeper", "b2fddaff-618e-4422-8c9f-49de49f67dfa", Xg) \
    X(RinPad, "Ring Pad", "5a8e7200-01e1-4861-81d4-a3530bbf0d96", Xg) \
    X(Ritual, "Ritual", "a0b7e7f0-c62f-41cf-8d09-ae3668d08616", Xg) \
    X(ToHeav, "To Heaven", "bce4206e-7c38-437f-8a32-520fef3dfc3c", Xg) \
    X(MilWay, "Milky Way", "473126dd-6d98-4933-8b0e-239c705c70c1", Xg) \
    X(Night, "Night", "c090b8f4-e471-40a8-9cfe-b00e516eabc9", Xg) \
    X(Gliste, "Glisten", "6db39af3-6462-45f8-bf6a-b966725473d2", Xg) \
    X(Puffy, "Puffy", "8f47adee-8c01-4b95-80e8-e3ce8b33f85c", Xg) \
    X(Mimicr, "Mimicry", "9fbad469-e220-420e-97b5-409e907d9eae", Xg) \
    X(Parasi, "Parasite", "5f6ccd1f-32f5-45bb-b9f2-953bfebdcce2", Xg) \
    X(Cicada, "Cicada", "401f56b6-ef80-48f3-9909-c852fe5a125a", Xg) \
    X(Beacon, "Beacon", "6b63d59f-300f-465c-b02a-f8d836c9972a", Xg) \
    X(GobTal, "Goblins' Talk", "a3ff7e5f-c40d-4eda-95f1-6540b8c94848", Xg) \
    X(Temple, "Temple", "3a0fa302-1677-40b0-93ec-6c846704598d", Xg) \
    X(BelCho, "Bell Choir", "11356f20-3b72-4b51-a62f-5ced4ed2abe1", Xg) \
    X(Dharma, "Dharma", "8df752cf-beec-42c9-bdd6-4aed735b769e", Xg) \
    X(Echoe2, "Echoes 2", "24fe99ce-6e01-4640-ba56-28b3d43273ff", Xg) \
    A(EchPan, "Echo Pan", Xg) \
    X(EchoBe, "Echo Bells", "f9754734-2a58-4f12-a970-b91cc7110d43", Xg) \
    X(BigPa1, "Big Pan", "f88e23cf-b560-404d-9f66-db474071976c", Xg) \
    X(SynPia, "Synth Piano", "10875373-03d9-4f54-8cbc-e4ddfda48d15", Xg) \
    X(Creati, "Creation", "39e0377e-88f4-4aa0-b026-05fd604334a0", Xg) \
    A(StaDus, "Star Dust", Xg) \
    X(ResoPa, "Resonant & Panning", "596d3a60-d8e2-4c8c-ad46-bab23ce5eb0f", Xg) \
    X(AnaEch, "Analog Echo", "1306095f-70ca-4e78-8949-6adc93840a13", Xg) \
    X(Starz, "Starz", "dbd6428d-158c-4d93-b9e1-21f55d4a49ba", Xg) \
    X(Odin, "Odin", "fd8c72a1-71aa-4527-b048-7de8227d102a", Xg) \
    X(DetuSi, "Detuned Sitar", "be2222d7-a120-4460-b3e4-14f3f1ead32c", Xg) \
    A(Sitar2, "Sitar 2", Xg) \
    X(Bhuj, "Bhuj", "c393ca61-3f56-4d98-abb2-54a5fd85f2d6", Xg) \
    X(RagSyn, "Raga Synth", "a31dcded-ba91-4244-a3ff-555ac9f4b6ca", Xg) \
    A(Tambra, "Tambra", Xg) \
    A(Tambur, "Tamboura", Xg) \
    A(MutBan, "Muted Banjo", Xg) \
    X(EleBan, "Electric Banjo", "1af997a0-8ea4-4930-adb6-afeb273cdd00", Xg) \
    A(Rabab, "Rabab", Xg) \
    A(Gopich, "Gopichant", Xg) \
    A(Oud, "Oud", Xg) \
    A(PiPa, "Pi Pa", Xg) \
    A(Tsugar, "Tsugaru", Xg) \
    X(FMKoto, "FM Koto", "07392369-7531-4a4b-8cc0-1c6f8eaebbdd", Xg) \
    X(TaiKin, "Taisho-kin", "359aeba3-75bb-4f63-af6f-8023594fb05e", Xg) \
    A(Kanoon, "Kanoon", Xg) \
    X(Zheng, "Zheng", "8af9cb3a-e512-48a7-b5af-fd4b5aafe816", Xg) \
    X(BigKal, "Big Kalimba", "5e0e8527-1e13-46bc-a297-9201d22f989b", Xg) \
    X(Thistl, "Thistle", "e5a88bb2-bd59-45a9-a56e-954e91f4ca9a", Xg) \
    X(Sheng, "Sheng", "5073ee18-089e-4e4e-8a5b-6d09ef2d49e2", Xg) \
    A(ErHu, "Er Hu", Xg) \
    X(BanHu, "Ban Hu", "e0a5f255-85a4-4b61-b55a-ef231721caf4", Xg) \
    X(JingHu, "Jing Hu", "f142a65f-f468-4dc4-a0de-e10c6197a2f2", Xg) \
    A(Shana2, "Shanai 2", Xg) \
    A(Pungi, "Pungi", Xg) \
    A(Hichir, "Hichiriki", Xg) \
    X(SuoNa, "Suo Na", "36dd101c-cd54-4c9a-bb94-3e9c1f260cdc", Xg) \
    X(TicBel, "Tickle Bell", "1fb40ed2-f1ad-4a2a-8342-de2bb4b57528", Xg) \
    A(Bonang, "Bonang", Xg) \
    X(Altair, "Altair", "46d62cc5-4158-41a1-bccb-79b5986e3e9f", Xg) \
    X(GameGo, "Gamelan Gongs", "9fca7724-78c4-48a1-a49c-de8a2a499007", Xg) \
    X(StGaGo, "Stereo Gamelan Gongs", "477c7c30-a902-44bc-bedc-3193a34bf9c9", Xg) \
    A(RamaCy, "Rama Cymbal", Xg) \
    X(AsiBel, "Asian Bells", "c40c2cb0-adf1-45ae-a030-e6d7b1c31ec0", Xg) \
    A(Atarig, "Atarigane", Xg) \
    X(Tablas, "Tablas", "de6d32c3-705c-4d2d-9388-e93ab74f3eda", Xg) \
    X(GlaPer, "Glass Percussion", "a2645cb7-fe7f-4a49-86d5-3750b98354ce", Xg) \
    X(ThaBel, "Thai Bells", "5dbf87ee-fa89-4a52-a320-f7e2297944f9", Xg) \
    A(Castan, "Castanets", Xg) \
    X(GraCas, "Gran Cassa", "da0e1814-a069-41e7-881f-63b27ffbe7b0", Xg) \
    A(MelTo2, "Melodic Tom 2", Xg) \
    A(ReaTom, "Real Tom", Xg) \
    A(RocTom, "Rock Tom", Xg) \
    X(TimSSe, "Tim's Set", "774f1e01-8b44-4db8-b92e-bedf73269dc1", Xg) \
    X(AnaTom, "Analog Tom", "c0dc1544-c423-4096-bd21-9a519799bf65", Xg) \
    X(ElecPe, "Electronic Percussion", "a88622ef-a1e2-4e6b-998f-1b1318a12759", Xg) \
    X(SynPer, "Synth Percussion", "21f9b564-105e-4e1f-b458-dadd8c2ce0d7", Xg) \
    A(RevCy2, "Reverse Cymbal 2", Xg) \
    A(RevCy3, "Reverse Cymbal 3", Xg) \
    A(RevSn1, "Reverse Snare 1", Xg) \
    A(RevSn2, "Reverse Snare 2", Xg) \
    A(RevKi1, "Reverse Kick 1", Xg) \
    X(ReCBaD, "Reverse Concert Bass Drum", "6a62ae15-ba86-4632-a973-257b41d77ce5", Xg) \
    A(RevTo1, "Reverse Tom 1", Xg) \
    A(RevTo2, "Reverse Tom 2", Xg) \
    X(CutNoi, "Cutting Noise", "d3b475c0-ce5a-48ec-b1a0-883391843a9b", Xg) \
    X(CutNo2, "Cutting Noise 2", "030d704e-6206-467d-af15-905e0619e75d", Xg) \
    X(DisCuN, "Distorted Cutting Noise", "aa2e3047-94a6-43e7-bb8e-d9b72f5b3f45", Xg) \
    A(StrSla, "String Slap", Xg) \
    A(BasSli, "Bass Slide", Xg) \
    A(PicScr, "Pick Scrape", Xg) \
    A(FlKyCl, "Flute Key Click", Xg) \
    X(Shower, "Shower", "307a8f12-7744-4c67-9fc9-fbcdfba6932b", Xg) \
    A(Thunde, "Thunder", Xg) \
    A(Wind, "Wind", Xg) \
    A(Stream, "Stream", Xg) \
    A(Bubble, "Bubble", Xg) \
    X(Feed, "Feed", "2f6ba3d3-953c-4f03-a81d-8cbf3d7c4574", Xg) \
    X(Cave, "Cave", "9c0f9663-5619-47d7-b887-9fe1bdd3bea7", Xg) \
    A(Dog, "Dog", Xg) \
    X(Horse, "Horse", "d871c724-6de4-44b8-a824-486cc32d2972", Xg) \
    A(BirTw2, "Bird Tweet 2", Xg) \
    A(Kitty, "Kitty", Xg) \
    A(Growl, "Growl", Xg) \
    X(Haunte, "Haunted", "b3fbde8f-a492-47ee-b9bb-ce826986aa43", Xg) \
    X(Ghost, "Ghost", "4c4c8f0f-36fd-41c1-aa04-eaff75137a6c", Xg) \
    X(Maou, "Maou", "344d1c46-1d16-4cb0-a8d0-6a582b6c7041", Xg) \
    X(Insect, "Insects", "8d081a07-de7a-4918-8fcb-c5510aa7705e", Xg) \
    X(Bacter, "Bacteria", "4a058624-b762-4dac-b6f2-7bb94a9102cb", Xg) \
    X(PhoCal, "Phone Call", "bed596de-6a65-4d16-9b14-4b71c58feef0", Xg) \
    X(DooSqu, "Door Squeak", "d70cf463-4fdf-4946-9a93-9c8efdd29261", Xg) \
    X(DooSla, "Door Slam", "16298c5f-de92-4a49-af47-4237026c57d9", Xg) \
    X(ScrCut, "Scratch Cut", "11cecd88-d909-4339-978e-5e9fbe7b9329", Xg) \
    X(ScrSpl, "Scratch Split", "c9611428-5bc1-44a7-8278-aaab953bbff5", Xg) \
    A(WinChm, "Wind Chime", Xg) \
    A(TelRi2, "Telephone Ring 2", Xg) \
    X(AnoScr, "Another Scratch", "279a7717-d1af-4539-b034-1222f4f1ea52", Xg) \
    X(TurTab, "Turn Table", "dad3d106-a382-4bdc-9813-c205f7c728cb", Xg) \
    X(CaEnIg, "Car Engine Ignition", "aac04544-9338-4edf-8877-b1f2a8306bc9", Xg) \
    X(CaTiSq, "Car Tires Squeal", "8251a3be-bcc8-4d62-b5a5-1e80c5d2b3f7", Xg) \
    X(CarPag, "Car Passing", "101927be-0546-4603-9d44-5e88bf498d32", Xg) \
    A(CarCrs, "Car Crash", Xg) \
    A(Siren, "Siren", Xg) \
    A(Train, "Train", Xg) \
    X(JetPla, "Jet Plane", "5d70ff3e-44f5-4536-a32d-6a29d788d48a", Xg) \
    A(Starsh, "Starship", Xg) \
    X(Burst, "Burst", "d097cc02-8b9c-4f6d-a068-583661e0537d", Xg) \
    X(RolCoa, "Roller Coaster", "554e8976-2f33-49ab-993d-f9ad479f21eb", Xg) \
    X(Submar, "Submarine", "5a7d0c1a-1180-45d7-91e3-04ff2de4011a", Xg) \
    X(Connec, "Connectivity", "90103bf7-8909-4dd3-b951-88019d0c950b", Xg) \
    X(Myster, "Mystery", "2ba00034-f3e9-4d53-bc2a-cd7b0f9a0c67", Xg) \
    X(Chargi, "Charging", "8aa009a8-ad7d-4f73-b68b-9b1c3dc46ae1", Xg) \
    X(Laugh, "Laugh", "02e85f89-efb3-4491-95d7-94cb71c103ad", Xg) \
    X(Scream, "Scream", "667a5e16-ce83-46c8-96dd-06fcb2458cce", Xg) \
    A(Punch, "Punch", Xg) \
    X(Heartb, "Heartbeat", "3b1458b8-f32b-40f3-aba4-a098f492cf03", Xg) \
    A(Footst, "Footsteps", Xg) \
    A(Appla2, "Applause 2", Xg) \
    A(MchGun, "Machine Gun", Xg) \
    X(LasGun, "Laser Gun", "df66c294-e2bd-4771-86ca-7f82e592d2f8", Xg) \
    A(Explos, "Explosion", Xg) \
    X(Firewo, "Firework", "97b6a206-8fa1-409a-bd43-ade2bbb44645", Xg) \
    X(Fireba, "Fireball", "561b2c7d-4db8-4054-8fcd-e876f3f87345", Xg) \
    /* Unknown placeholders */ \
    X(Unk01, "Unknown instrument 1", "f51dc0e6-f5d2-4768-8086-b72a6b6a7e73", Unknown) \
    X(Unk02, "Unknown instrument 2", "dd813f47-35fe-47ef-945b-af2af6aee841", Unknown) \
    X(Unk03, "Unknown instrument 3", "cc011bbe-2547-4068-839d-6df8bf2581f8", Unknown) \
    X(Unk04, "Unknown instrument 4", "26dce063-0741-4227-b7b7-e5ea5a0e4c2d", Unknown) \
    X(Unk05, "Unknown instrument 5", "9c60ce8d-b8ba-46fd-95e3-5f8b99689b5b", Unknown) \
    X(Unk06, "Unknown instrument 6", "929ca0b6-6ff5-45a5-aa13-742987995684", Unknown) \
    X(Unk07, "Unknown instrument 7", "733ce79d-b1b9-4629-a031-980695709959", Unknown) \
    X(Unk08, "Unknown instrument 8", "a391ebad-52b4-4576-9211-9cac5881a833", Unknown) \
    X(Unk09, "Unknown instrument 9", "afd0dce6-0323-49ad-b70c-672694b9eef0", Unknown) \
    X(Unk10, "Unknown instrument 10", "c40af92d-e021-4bea-a2f6-38b6b47ab5ab", Unknown) \
    X(Unk11, "Unknown instrument 11", "a1b6391d-e140-4e8b-9823-7a36b27736d5", Unknown) \
    X(Unk12, "Unknown instrument 12", "6dbe3855-9d8f-452d-ae71-3aab24d055a9", Unknown) \
    X(Unk13, "Unknown instrument 13", "e91e28a6-4864-4783-8090-2e2f5570a3f6", Unknown) \
    X(Unk14, "Unknown instrument 14", "eecd1e34-1202-46ea-83ea-bcd22f542d9d", Unknown) \
    X(Unk15, "Unknown instrument 15", "0c7560cd-ae84-405b-b3eb-112a3b05c353", Unknown) \
    X(Unk16, "Unknown instrument 16", "cf9aea5c-a392-4d60-9a2c-222e14c68a30", Unknown)
