/**
 * Built-in melodic instrument names and their collection memberships.
 *
 * The GM voices are shared by all four collections. Other catalog voices
 * remain distinct unless their equivalence is established.
 * Names are based on the jzz-midi-gm 1.4.1 catalog:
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

#define BW_BUILT_IN_INSTRUMENTS(X) \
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
    X(OrcHar, "Orchestral Harp", "7428e897-e409-436a-bf11-7f52df3f2bf3", All) \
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
    X(AcGrPW, "Acoustic Grand Piano (wide) [GM2]", "d38ac8f1-1051-4910-ae9e-91673e0ba61e", Gm2) \
    X(AcGrPD, "Acoustic Grand Piano (dark) [GM2]", "02bb6571-0238-473a-9886-21dde13688c3", Gm2) \
    X(BrAcPW, "Bright Acoustic Piano (wide) [GM2]", "8776f154-8812-4bb6-b4f3-b57a68b84b9f", Gm2) \
    X(ElGrPW, "Electric Grand Piano (wide) [GM2]", "f582c869-8433-45bb-83cd-6e3a5d2ef1ad", Gm2) \
    X(HoToPW, "Honky-tonk Piano (wide) [GM2]", "84f27d51-fc43-448a-8e90-a039205bce11", Gm2) \
    X(DeElP1, "Detuned Electric Piano 1 [GM2]", "e34d4201-f3c2-4920-b5dd-e438e0161573", Gm2) \
    X(ElP1VM, "Electric Piano 1 (velocity mix) [GM2]", "03e8efbd-d5c1-4cc4-bc60-39b848dfa026", Gm2) \
    X(ElPi60, "60's Electric Piano [GM2]", "992b1642-3aaa-4e6e-98a1-900a916a008d", Gm2) \
    X(DeElPi, "Detuned Electric Piano [GM2]", "208228d0-9cd4-4eed-8b69-178cccf98c45", Gm2) \
    X(ElP2VM, "Electric Piano 2 (velocity mix) [GM2]", "81b9e9da-5eaf-4cf3-acc1-898da3e3b66a", Gm2) \
    X(EPLege, "EP Legend [GM2]", "b0ff3f72-174e-46d3-ad1c-6813effd9ede", Gm2) \
    X(EPPhas, "EP Phase [GM2]", "b74c5226-f653-43be-ac80-e2714c288f2c", Gm2) \
    X(HaOcMi, "Harpsichord (octave mix) [GM2]", "bfc746f0-7dc9-4cda-a817-d84fa1404980", Gm2) \
    X(HarWid, "Harpsichord (wide) [GM2]", "e2c0661d-43dd-4544-93fa-66364c51b569", Gm2) \
    X(HaWiKO, "Harpsichord (with key off) [GM2]", "16205522-7a8b-4c19-9ec8-302cf4536866", Gm2) \
    X(PuClG2, "Pulse Clavinet [GM2]", "65ca29cd-2757-4489-abef-86d9c80ce0ef", Gm2) \
    X(VibWid, "Vibraphone (wide) [GM2]", "4767c642-770d-46ed-8b55-32bf1ab11e86", Gm2) \
    X(MarWid, "Marimba (wide) [GM2]", "4a4ef04c-f188-4f09-bb35-1ef36e30830b", Gm2) \
    X(ChBeG2, "Church Bell [GM2]", "9eaa1993-bf0e-41b1-8f44-3513a1dbfebe", Gm2) \
    X(CariG2, "Carillon [GM2]", "293d4e6c-d16c-4e2f-932b-2bf38e75abbd", Gm2) \
    X(DeDOG2, "Detuned Drawbar Organ [GM2]", "e57d4c61-d803-4bb0-a59e-8ac4e181aa11", Gm2) \
    X(It60Or, "Italian 60's Organ [GM2]", "82803eb7-1663-4ed4-b58c-c693111d9fb5", Gm2) \
    X(DrO2G2, "Drawbar Organ 2 [GM2]", "644790c3-ef7b-425a-94e1-52fee65c3866", Gm2) \
    X(DePOG2, "Detuned Percussive Organ [GM2]", "9f13ad12-427b-4e7a-a306-b7bd7e179cdd", Gm2) \
    X(PeO2G2, "Percussive Organ 2 [GM2]", "a0bf8577-8091-4c19-9c7a-3294da17935f", Gm2) \
    X(ChOrOM, "Church Organ (octave mix) [GM2]", "7366f273-763d-4cf5-9681-db1374233f2e", Gm2) \
    X(DeChOr, "Detuned Church Organ [GM2]", "bfd986c0-4886-4218-a06e-fde47b2f3394", Gm2) \
    X(PuOrG2, "Puff Organ [GM2]", "6bd80458-c558-428d-ae5d-d04cf39cce9a", Gm2) \
    X(Accor2, "Accordion 2 [GM2]", "07ad95fe-6de6-4d56-be4b-93a9fdbb8a11", Gm2) \
    X(UkulG2, "Ukulele [GM2]", "116a88d0-8630-4866-b83b-02925a715dd5", Gm2) \
    X(AcGNKO, "Acoustic Guitar (nylon + key off) [GM2]", "68de7bda-0b1f-4ac8-9ace-df836e2f4a7a", Gm2) \
    X(AcGuN2, "Acoustic Guitar (nylon 2) [GM2]", "caf0942f-f03c-4e6d-9049-07b92f92c7ad", Gm2) \
    X(StGu12, "12-Strings Guitar [GM2]", "0e541e79-a537-4b39-8334-bc0cabd64bf1", Gm2) \
    X(MandG2, "Mandolin [GM2]", "9b82e03e-7b52-432b-96e5-a9e6bc64ab24", Gm2) \
    X(SGBSG2, "Steel Guitar with Body Sound [GM2]", "2fb8ddf1-1576-4e27-9861-42d770a421b1", Gm2) \
    X(ElGuPS, "Electric Guitar (pedal steel) [GM2]", "e03060c8-4cb4-4753-b5a1-77109b51c5db", Gm2) \
    X(ElGuDC, "Electric Guitar (detuned clean) [GM2]", "34ebb744-c501-41f2-a67d-72925f04f5c5", Gm2) \
    X(MiTGG2, "Mid Tone Guitar [GM2]", "d710e515-afe8-4de8-ab5d-18b35ac37409", Gm2) \
    X(ElGuFC, "Electric Guitar (funky cutting) [GM2]", "fa5da85a-6614-48be-a794-34f92ed4f6ef", Gm2) \
    X(ElGMVS, "Electric Guitar (muted velo-sw) [GM2]", "2daa11b0-7ed4-4bd6-9691-e39a49cafa3a", Gm2) \
    X(JaMaG2, "Jazz Man [GM2]", "a981aaad-4388-4200-8601-dd347fe7264c", Gm2) \
    X(GuPiG2, "Guitar Pinch [GM2]", "ec8c16c5-cccb-4489-8583-72cd1da3958f", Gm2) \
    X(DiGuWF, "Distortion Guitar (with feedback) [GM2]", "eed018eb-dbb1-4d67-bfa7-89e3fcad490a", Gm2) \
    X(DiRGG2, "Distorted Rhythm Guitar [GM2]", "8805547b-bb55-441a-9b2e-bdf54b5c64b4", Gm2) \
    X(GuFeG2, "Guitar Feedback [GM2]", "f5242707-f703-4f59-8890-f8d6062b4aec", Gm2) \
    X(FiSBG2, "Finger Slap Bass [GM2]", "7d19e160-4657-4fd2-a7fb-ec92717a622d", Gm2) \
    X(SyBaWa, "Synth Bass (warm) [GM2]", "b670c614-762b-49cc-8b54-0f4f3c2875bc", Gm2) \
    X(SyBa3R, "Synth Bass 3 (resonance) [GM2]", "f9338162-a7ee-4680-84af-c93d230f7a04", Gm2) \
    X(ClBaG2, "Clavi Bass [GM2]", "b3e88f8e-586f-40cf-94ec-719e46a41794", Gm2) \
    X(HammG2, "Hammer [GM2]", "a5b21488-a2a3-469f-9eeb-10c5473bd0ea", Gm2) \
    X(SyBa4A, "Synth Bass 4 (attack) [GM2]", "ee2a65d9-4866-4250-ad44-0ca5958aa1a2", Gm2) \
    X(SyBaRu, "Synth Bass (rubber) [GM2]", "d14fe0d5-8764-441c-bb72-067c5f81b91f", Gm2) \
    X(AtPuG2, "Attack Pulse [GM2]", "588fc14a-b65d-4ca9-bde8-cd0365c64af1", Gm2) \
    X(ViSlAt, "Violin (slow attack) [GM2]", "cf9c3c56-6ab7-44e1-8a5e-6ded78b5bcd5", Gm2) \
    X(YaChG2, "Yang Chin [GM2]", "caf87049-2ee1-4011-a4b0-420d6b7fcd00", Gm2) \
    X(StAnBr, "Strings and Brass [GM2]", "44ed270d-2f2e-4c7c-b878-9f70d2c5e22e", Gm2) \
    X(St60G2, "60s Strings [GM2]", "906e1d09-b96d-460d-9310-c77d9793ca2e", Gm2) \
    X(SyS3G2, "Synth Strings 3 [GM2]", "3dd6248a-8a08-41e1-ab66-1111fdbbd33b", Gm2) \
    X(ChAaG2, "Choir Aahs [GM2]", "b0170cfd-d941-4418-9a91-7f7a5bed5d84", Gm2) \
    X(HummG2, "Humming [GM2]", "48ea5766-f3a7-46db-9dcb-2bcea6d42a52", Gm2) \
    X(AnVoG2, "Analog Voice [GM2]", "9966fcc5-87e8-4b18-8a13-7e0186b11d5a", Gm2) \
    X(BaHPG2, "Bass Hit Plus [GM2]", "ce137c12-713e-4014-8b6f-5dba7464a83c", Gm2) \
    X(Hi6tG2, "6th Hit [GM2]", "f93a59ad-174f-47d8-9005-bb9b233e2277", Gm2) \
    X(EuHiG2, "Euro Hit [GM2]", "55bae73d-c4e8-4a23-af73-026e0fcd8f31", Gm2) \
    X(DaTSG2, "Dark Trumpet Soft [GM2]", "5868b2d4-f5d5-4c2d-8e21-325b20c4b5cb", Gm2) \
    X(Tro2G2, "Trombone 2 [GM2]", "36fd78c0-5b4d-44d9-8855-0334f6c076d9", Gm2) \
    X(BrTrG2, "Bright Trombone [GM2]", "71f59075-4d8e-4c5d-9ec2-53de9fe94b24", Gm2) \
    X(MuT2G2, "Muted Trumpet 2 [GM2]", "76283a0a-7451-4ce1-9ef5-f02d7d575c8e", Gm2) \
    X(FrHo2W, "French Horn 2 (warm) [GM2]", "61afaef3-5bdf-4f9c-9be9-4e67f6441d19", Gm2) \
    X(BrS2OM, "Brass Section 2 (octave mix) [GM2]", "863d8d7e-1d8f-4414-bb34-8ed4cfcb2020", Gm2) \
    X(SyB3G2, "Synth Brass 3 [GM2]", "268e05b7-a3ca-4800-b3c0-071e8af0b3f1", Gm2) \
    X(AnSyB1, "Analog Synth Brass 1 [GM2]", "b706db22-ccae-49a1-9579-4fcb6ef571ce", Gm2) \
    X(JuBrG2, "Jump Brass [GM2]", "0ccbe22e-ad00-4533-b1f2-61c5a5bf6a5d", Gm2) \
    X(SyB4G2, "Synth Brass 4 [GM2]", "bdbbf2ea-d181-44af-b257-53cd8353190d", Gm2) \
    X(AnSyB2, "Analog Synth Brass 2 [GM2]", "fb53ca34-fabf-4f5c-884d-259ba5bbd4dd", Gm2) \
    X(Le1AS2, "Lead 1a (square 2) [GM2]", "40c3ea98-27b5-4203-b499-fbadbbbdcd8f", Gm2) \
    X(Le1BSi, "Lead 1b (sine) [GM2]", "66fa7f5d-8fd9-4027-835a-508645ba9221", Gm2) \
    X(Le2AS2, "Lead 2a (sawtooth 2) [GM2]", "8de346cc-1e85-411c-8272-69f008df3718", Gm2) \
    X(Le2BSP, "Lead 2b (saw + pulse) [GM2]", "00c20006-fe03-4ed9-a1b5-2e03155b6424", Gm2) \
    X(Le2CDS, "Lead 2c (double sawtooth) [GM2]", "98d3be73-6bcd-4938-8b9a-d24c852e8c11", Gm2) \
    X(Le2DSA, "Lead 2d (sequenced analog) [GM2]", "6d8fbea5-8408-45f4-b29e-a7af391265de", Gm2) \
    X(Le5AWL, "Lead 5a (wire lead) [GM2]", "ba434822-2ae2-46f7-9750-b68c6f259de3", Gm2) \
    X(Le8ASW, "Lead 8a (soft wrl) [GM2]", "6a5c7a1b-89d0-46f0-84c1-eb5746abc202", Gm2) \
    X(Pa2ASP, "Pad 2a (sine pad) [GM2]", "f29498f5-700f-46d7-8c99-68801856bfdc", Gm2) \
    X(Pa4AIt, "Pad 4a (itopia) [GM2]", "4cc2a37f-65f5-4175-881c-4ee1b16fefa2", Gm2) \
    X(FX3ASM, "FX 3a (synth mallet) [GM2]", "bf1e71c2-6ea6-4533-b3f2-bdbe6a82b5f6", Gm2) \
    X(FX7AEB, "FX 7a (echo bell) [GM2]", "92eb6348-b120-4e15-b448-78f0ef64776a", Gm2) \
    X(FX7BEP, "FX 7b (echo pan) [GM2]", "b46203ad-d72f-4bb1-85af-a98207d7590a", Gm2) \
    X(Sit2Be, "Sitar 2 (bend) [GM2]", "cb21cb10-07d6-4d5d-b26d-3c028e0e0e01", Gm2) \
    X(TaKoG2, "Taisho Koto [GM2]", "26749ecb-8890-4bd4-8b8d-2ef11bca88cb", Gm2) \
    X(CastG2, "Castanets [GM2]", "0c70c095-9d8a-417f-9d07-518a88e8f96b", Gm2) \
    X(CoBDG2, "Concert Bass Drum [GM2]", "f7724fba-25e1-4ae2-a4a6-4e643456343b", Gm2) \
    X(MeTo2P, "Melodic Tom 2 (power) [GM2]", "cb205d14-f49b-4e6c-a541-15601e054e8b", Gm2) \
    X(RhBoTo, "Rhythm Box Tom [GM2]", "3f8fc41d-09e7-4741-9a6f-0cf4a750e856", Gm2) \
    X(EleDru, "Electric Drum [GM2]", "338b8d65-e671-4f48-b93f-5e34a452550a", Gm2) \
    X(GuCuNo, "Guitar Cutting Noise [GM2]", "6d693343-b370-4868-870f-10f22ff792fa", Gm2) \
    X(AcBaSS, "Acoustic Bass String Slap [GM2]", "d21cbf48-e0ed-4a8d-b091-f31408d09388", Gm2) \
    X(FlKCG2, "Flute Key Click [GM2]", "6c9acb3d-233a-4ad7-8945-3ba9ba484eb3", Gm2) \
    X(RainG2, "Rain [GM2]", "a232ce2e-c89c-4206-b406-08f8ada11500", Gm2) \
    X(ThunG2, "Thunder [GM2]", "92d2f72f-3cf6-47ac-84f2-4afa8305b1c7", Gm2) \
    X(WindG2, "Wind [GM2]", "26d77bc4-21b2-452d-bc62-bf76cfe0784c", Gm2) \
    X(StreG2, "Stream [GM2]", "8cffd732-f666-4c92-9ba8-a53a00bf5b04", Gm2) \
    X(BubbG2, "Bubble [GM2]", "1ecf0046-aa98-448a-868c-f897360094ea", Gm2) \
    X(DogG2, "Dog [GM2]", "a29fcacf-5df0-48fd-8864-baa63224e2b6", Gm2) \
    X(HorGal, "Horse Gallop [GM2]", "9a5b25a2-740a-403d-b5f2-c68972acbae5", Gm2) \
    X(BiT2G2, "Bird Tweet 2 [GM2]", "34010e37-c33f-4afa-8473-e7df04031601", Gm2) \
    X(TeR2G2, "Telephone Ring 2 [GM2]", "f019324d-05c6-4d88-a804-f2737b6f57c4", Gm2) \
    X(DoCrG2, "Door Creaking [GM2]", "845d9edf-e595-4ed6-b315-408361d42712", Gm2) \
    X(DoorG2, "Door [GM2]", "dab1da6e-2219-4df0-aef1-18f8c61ceb4f", Gm2) \
    X(ScraG2, "Scratch [GM2]", "83b72964-952d-4f47-ae0c-b7f18e01e4e2", Gm2) \
    X(WiChG2, "Wind Chime [GM2]", "e2630d5b-1b85-45fa-8827-2a4b1a1f1a2e", Gm2) \
    X(CarEng, "Car Engine [GM2]", "f2a181cb-bb50-40e1-a0f3-5d491c306ee2", Gm2) \
    X(CarSto, "Car Stop [GM2]", "ee99cbd4-e957-451b-8791-80d04c07b280", Gm2) \
    X(CarPas, "Car Pass [GM2]", "d96c3e1c-27dc-4a29-abf0-fbea1327968f", Gm2) \
    X(CaCrG2, "Car Crash [GM2]", "f7602dbc-9512-4290-8391-831ee5abceb4", Gm2) \
    X(SireG2, "Siren [GM2]", "bd171a8d-58b4-486d-bfab-2d26f972de50", Gm2) \
    X(TraiG2, "Train [GM2]", "10aaa622-c780-4e9f-8bb8-e585f0a2e42f", Gm2) \
    X(JetpG2, "Jetplane [GM2]", "a682bb64-c77e-4a60-919a-4edea2473fa9", Gm2) \
    X(StarG2, "Starship [GM2]", "3e4412a9-3d40-4b8f-88b3-c46b401c70d3", Gm2) \
    X(BuNoG2, "Burst Noise [GM2]", "c21fbc20-f240-4d39-8732-909d96ef6d9f", Gm2) \
    X(LaugG2, "Laughing [GM2]", "fc1d6a5f-f015-4de7-86e5-39f1f7388e37", Gm2) \
    X(ScreG2, "Screaming [GM2]", "18d939a6-cc44-49f4-be82-435acc5a4d26", Gm2) \
    X(PuncG2, "Punch [GM2]", "06c4c0db-d1e2-4ecd-a17a-25f6415cab15", Gm2) \
    X(HeBeG2, "Heart Beat [GM2]", "72a7d0c2-0e45-4f39-9d9a-5aaded0b8464", Gm2) \
    X(FootG2, "Footsteps [GM2]", "82b1856f-10c3-427c-b327-72ab3bd01ced", Gm2) \
    X(MaGuG2, "Machine Gun [GM2]", "6053a166-2fe3-4ee2-8440-8ffcfaa0496d", Gm2) \
    X(LaseG2, "Lasergun [GM2]", "1e54f76a-1c52-4f30-9a6a-8db93e3b81d2", Gm2) \
    X(ExplG2, "Explosion [GM2]", "5de74f3b-65d0-46d5-89ea-df13804ec56c", Gm2) \
    /* GS */ \
    X(UprPia, "Upright Piano [GS]", "6f45b2db-be1f-47c1-b46d-8fed0e076494", Gs) \
    X(MilPia, "Mild Piano [GS]", "b105b734-e841-4bb3-abec-1880c6f9f565", Gs) \
    X(UpPiWi, "Upright Piano Wide [GS]", "bc23a253-e149-47b3-be43-ed51436c130d", Gs) \
    X(MiPiWi, "Mild Piano Wide [GS]", "2c829765-ffed-4f93-b7cd-1e760c1b515c", Gs) \
    X(EurPia, "European Pianoforte [GS]", "efa9ef17-d57a-4bc5-926f-9ae7f5d8165e", Gs) \
    X(PiaStr, "Piano + Strings [GS]", "2e36fb74-0be9-462c-9f12-121475fdc5f7", Gs) \
    X(PiaSt2, "Piano + Strings 2 [GS]", "08f906b5-7186-40ac-a3e1-087627dbed3a", Gs) \
    X(PiaCh1, "Piano + Choir 1 [GS]", "b353ff65-b8bf-4e23-be7a-6751572f2ae5", Gs) \
    X(PiaCh2, "Piano + Choir 2 [GS]", "dbc81dd4-30af-4030-aaf6-2be1c02577a1", Gs) \
    X(PopPia, "Pop Piano [GS]", "f8562d42-e861-4b33-ab7d-5e58a2f283a2", Gs) \
    X(RocPia, "Rock Piano [GS]", "7156b7c6-0770-42e3-a76e-285877a41629", Gs) \
    X(PoPiWi, "Pop Piano Wide [GS]", "5dc285ef-a099-408b-bf47-7fa279e29286", Gs) \
    X(RoPiWi, "Rock Piano Wide [GS]", "9c0c0401-3c3b-4688-bfb1-e6124be0cc1a", Gs) \
    X(DanPia, "Dance Piano [GS]", "e7b67250-f683-479d-9456-41b1b58de02f", Gs) \
    X(ElGPR1, "Electric Grand Piano + Rhodes 1 [GS]", "64c08778-6bbb-4ea4-be6d-52c6ae5a3f23", Gs) \
    X(ElGPR2, "Electric Grand Piano + Rhodes 2 [GS]", "c882679b-89bc-4664-bcad-5a8c5349e4cf", Gs) \
    X(Pia3Wi, "Piano 3 Wide [GS]", "2488911c-acfd-49cc-ae93-e48170223e21", Gs) \
    X(HonTo2, "Honky-tonk 2 [GS]", "cfd20d71-ef7e-4910-be54-ea833c9a9e32", Gs) \
    X(SySoEP, "Synth Soft Electric Piano [GS]", "981d5ba6-79b1-4263-b20c-597bc21f720c", Gs) \
    X(ChElPi, "Chorus Electric Piano [GS]", "946d5299-a47f-4f50-bb31-cbc720dff181", Gs) \
    X(SiRhPi, "Silent Rhodes Piano [GS]", "2dc6a978-e72a-44ac-922d-4e5b3740274e", Gs) \
    X(FMSAEP, "FM + SA Electric Piano [GS]", "dcd5bb97-9ffc-44db-ab2a-fa888d38941c", Gs) \
    X(DiElPi, "Distortion Electric Piano [GS]", "0f8780b1-cc80-4fcd-b6c0-5ced6206c436", Gs) \
    X(Wurly, "Wurly [GS]", "6637935a-7c9f-40b2-943a-7547002d0aa7", Gs) \
    X(HaRhPi, "Hard Rhodes Piano [GS]", "d641ae4d-e2b9-49ef-810e-8ec65366c326", Gs) \
    X(MeRhPi, "Mellow Rhodes Piano [GS]", "8c6a862a-f04f-43a9-9077-2a2b2b5fdb6d", Gs) \
    X(ElePi3, "Electric Piano 3 [GS]", "1046c319-0c29-435c-b644-1d2133ebaf07", Gs) \
    X(DeElP2, "Detuned Electric Piano 2 [GS]", "80bfcca6-bdf8-4501-8937-c6b7f9ee0acd", Gs) \
    X(DeElP3, "Detuned Electric Piano 3 [GS]", "2da24ebf-79c7-4bcb-be31-5de7d93beb1a", Gs) \
    X(ElPiLe, "Electric Piano Legend [GS]", "d5118355-64af-45b2-8fe0-49b20f66635d", Gs) \
    X(SyFMEP, "Synth FM Electric Piano [GS]", "303d0faf-48bf-4b5e-bff0-1a506279cf73", Gs) \
    X(HaFMEP, "Hard FM Electric Piano [GS]", "2fe3a76e-f9f2-48a4-8a55-fa10eed6fd01", Gs) \
    X(ElPiPh, "Electric Piano Phase [GS]", "deabd9b1-806e-4afd-b4fc-000c9d6c0e57", Gs) \
    X(Har2Gs, "Harpsichord 2 [GS]", "df64c1d8-cc02-4615-8898-30839013267f", Gs) \
    X(Har3Gs, "Harpsichord 3 [GS]", "3b8d73b7-00b9-4665-83f0-1f35285cf590", Gs) \
    X(CouHar, "Coupled Harpsichord [GS]", "1678e35c-020b-4fd2-935f-72849a083874", Gs) \
    X(HarpWi, "Harpsichord Wide [GS]", "5c2ffb61-2231-47dc-84ac-517986b51fd8", Gs) \
    X(HarOve, "Harpsichord Overdriven [GS]", "e199838a-5f43-4e23-b3cd-44dd2806fcd1", Gs) \
    X(SyHaGs, "Synth Harpsichord [GS]", "c0e8fa8b-ba3e-49bd-b38e-6ba60439d1d1", Gs) \
    X(Clavi2, "Clavinet 2 [GS]", "549eac2c-31bd-4d2d-b20f-517e79b8a09c", Gs) \
    X(AttCl1, "Attack Clavinet 1 [GS]", "58371701-fd8b-48d6-8d7b-561bed1e5259", Gs) \
    X(AttCl2, "Attack Clavinet 2 [GS]", "64a3ddf8-f8f3-4957-b1e6-67d1666a8a25", Gs) \
    X(ComCla, "Comp Clavinet [GS]", "8b0c8715-41b3-424f-926d-64c7728d31f0", Gs) \
    X(ResCla, "Resonant Clavinet [GS]", "bd683d46-55e8-4b79-88d4-96a2c6d459b1", Gs) \
    X(PhaCla, "Phase Clavinet [GS]", "f0f7ab66-e4af-4150-b683-419975f7642f", Gs) \
    X(ClaOve, "Clavinet Overdriven [GS]", "d4f95f10-769a-496b-a1da-6053544b79be", Gs) \
    X(AnaCla, "Analog Clavinet [GS]", "adb2ad70-cc43-444e-abd3-edaf70838b5b", Gs) \
    X(JP8Cl1, "JP8 Clavinet 1 [GS]", "d865f75c-ac27-4bea-be6c-0d4ab0cb0c62", Gs) \
    X(JP8Cl2, "JP8 Clavinet 2 [GS]", "d8df5f78-e83b-4247-b664-b329fa9d4a36", Gs) \
    X(SyRiCl, "Synth Ring Clavinet [GS]", "10ef7a57-e115-4f63-8680-eb3fc7fb6808", Gs) \
    X(SyDiCl, "Synth Distortion Clavinet [GS]", "8c216ffb-cffd-449e-a197-11e7505c43f5", Gs) \
    X(J8000C, "JP8000 Clavinet [GS]", "d1da1754-cc5c-40c1-9e6b-912471c906e2", Gs) \
    X(PuClGs, "Pulse Clavinet [GS]", "fed23b17-a4f3-42b6-bcaf-2af2007b1ea3", Gs) \
    X(PopCel, "Pop Celesta [GS]", "7a78598a-466f-4781-8350-2cca9fe2222f", Gs) \
    X(MusBo2, "Music Box 2 [GS]", "08936d97-6577-4d93-bf93-d4772a12e47c", Gs) \
    X(SyMuBo, "Synth Music Box [GS]", "109dbc0f-06f5-43df-bc2a-17021f93e31a", Gs) \
    X(PopVib, "Pop Vibraphone [GS]", "6983dc98-9c5f-48d1-8e1f-d356b1cf3b1d", Gs) \
    X(VibrWi, "Vibraphone Wide [GS]", "5951eeac-061c-43a1-8dd5-5c762a56b35f", Gs) \
    X(Vbrphn, "Vibraphones [GS]", "cd3cf569-40ce-463c-ba52-5cdc51bae24c", Gs) \
    X(MariWi, "Marimba Wide [GS]", "7b823aca-2742-42e0-8e44-604ac7f743f3", Gs) \
    X(Barafo, "Barafon [GS]", "521c5326-9fe5-4d06-b3a9-13f59d768d45", Gs) \
    X(Baraf2, "Barafon 2 [GS]", "d3168703-6d92-4512-8289-5906275cf9e5", Gs) \
    X(LogDru, "Log drum [GS]", "82b5d239-7252-4167-9487-1762f09cfa16", Gs) \
    X(XylWid, "Xylophone Wide [GS]", "52a1b6b2-6c4e-485c-8a93-53c296325956", Gs) \
    X(ChBeGs, "Church Bell [GS]", "fe905bfc-d961-4fee-861a-2ed347f6f0b6", Gs) \
    X(CariGs, "Carillon [GS]", "4b834753-db01-4013-882a-9f6c246d4520", Gs) \
    X(ChuBe2, "Church Bell 2 [GS]", "e210af2c-49cf-45ff-ae29-e28bbd18797c", Gs) \
    X(TuBeWi, "Tubular Bell Wide [GS]", "1f9e354a-c374-40b0-a445-74eeb6e839f1", Gs) \
    X(Santu2, "Santur 2 [GS]", "8f691ea3-9682-4562-af81-038ccc33e110", Gs) \
    X(Santu3, "Santur 3 [GS]", "30b73479-d2ad-4e12-a250-6547ac3be38e", Gs) \
    X(CimbGs, "Cimbalom [GS]", "8034d2f4-6e78-4a9c-9736-7dc9b43af980", Gs) \
    X(Zithe1, "Zither 1 [GS]", "c40e76d4-dbaa-40c1-b565-370e0685d7d7", Gs) \
    X(Zithe2, "Zither 2 [GS]", "da33d1fc-0a39-4c0c-baef-ccf0a177bd94", Gs) \
    X(DulcGs, "Dulcimer [GS]", "230cb6bb-6155-459c-bc9f-190a0dc8a33d", Gs) \
    X(Org101, "Organ 101 [GS]", "fad5efbc-f05c-4476-9cfb-b230d52cd050", Gs) \
    X(FulOr1, "Full Organ 1 [GS]", "aad863f3-a82e-4098-8021-4e87f8a8a15c", Gs) \
    X(FulOr2, "Full Organ 2 [GS]", "c09196b8-366e-4f19-a4fe-cb3bc9be4d61", Gs) \
    X(FulOr3, "Full Organ 3 [GS]", "f88f4718-0da2-4ef7-8f4e-0939c1a82582", Gs) \
    X(FulOr4, "Full Organ 4 [GS]", "8d062d07-adb4-4bd4-812a-5f2a2e4a0b53", Gs) \
    X(FulOr5, "Full Organ 5 [GS]", "059534c5-ff80-4a06-8f89-48500659a3d9", Gs) \
    X(FulOr6, "Full Organ 6 [GS]", "d6378198-039c-47b3-bf9c-f9fdcd42af85", Gs) \
    X(TreOrg, "Tremolo Organ [GS]", "059bd6ec-bd36-4464-9083-005144347a86", Gs) \
    X(OrgOve, "Organ Overdriven [GS]", "e127384a-ea19-42cd-8a0f-2c8b5a0a266b", Gs) \
    X(FulOr7, "Full Organ 7 [GS]", "78422480-baef-4c83-bc25-59df98f283fc", Gs) \
    X(FulOr8, "Full Organ 8 [GS]", "1adc84c3-1029-4bf0-aa4e-e0f97aa23b4f", Gs) \
    X(FulOr9, "Full Organ 9 [GS]", "098c19cc-7366-411d-aa1c-51b2c9cb7673", Gs) \
    X(Org601, "60's Organ 1 [GS]", "f83d7dbe-b7c1-4a02-920d-d357398f6b48", Gs) \
    X(Org602, "60's Organ 2 [GS]", "f97bdd2d-10ff-45dd-a718-f572b1e31fce", Gs) \
    X(Org603, "60's Organ 3 [GS]", "506349ae-b1ae-4127-be53-e31e0018f251", Gs) \
    X(FarOrg, "Farf Organ [GS]", "8cce55cc-ae02-4133-8c76-aaadb52fea46", Gs) \
    X(CheOrg, "Cheese Organ [GS]", "9c2471ff-58eb-441b-81ea-415585a4f372", Gs) \
    X(D50Org, "D-50 Organ [GS]", "b89d9935-85dc-4e26-b980-f0016ccad5e4", Gs) \
    X(JunOrg, "JUNO Organ [GS]", "74e50eee-a217-45a4-b78a-3eeb460d844c", Gs) \
    X(HybOrg, "Hybrid Organ [GS]", "49cb9ff0-0360-426b-9090-dfbb4041db7a", Gs) \
    X(VSOrga, "VS Organ [GS]", "e47690ca-d852-4210-81b7-737d2451fb8f", Gs) \
    X(DiChOr, "Digital Church Organ [GS]", "9e00a03e-1655-488b-9d37-b47c1c0e8e1a", Gs) \
    X(JX8POr, "JX-8P Organ [GS]", "8e4bef6c-8ed2-499c-ae46-bde4ad065d3e", Gs) \
    X(FMOrGs, "FM Organ [GS]", "d8d57419-03fd-4f44-a557-6f810acab074", Gs) \
    X(ElOr70, "70's Electric Organ [GS]", "e7ce038b-e563-4461-aff1-7bac33276897", Gs) \
    X(EvBOGs, "Even Bar Organ [GS]", "7277073f-a7d7-454c-b30b-fa9c96893ac8", Gs) \
    X(OrBaGs, "Organ Bass [GS]", "7e0b8013-5d3f-40f3-b67c-c03ab9fb4504", Gs) \
    X(Org5th, "5th Organ [GS]", "3bb4352d-f8e6-4a9b-a099-16d58b1453b3", Gs) \
    X(JaOrGs, "Jazz Organ [GS]", "3ebcf666-95a4-4c16-8ef0-5c2dd0e67286", Gs) \
    X(ElO162, "Electric Organ 16+2 [GS]", "8c4be5dc-09b7-4f58-a9a2-ceb19fbcfa22", Gs) \
    X(JazOr2, "Jazz Organ 2 [GS]", "2588a6c1-7271-429b-bb30-4f8281e7fec1", Gs) \
    X(JazOr3, "Jazz Organ 3 [GS]", "bdd3b5f8-9bff-4ac8-98a7-625e8be7ef0b", Gs) \
    X(JazOr4, "Jazz Organ 4 [GS]", "f4fdd15e-445b-455b-918f-accd0ed33247", Gs) \
    X(JazOr5, "Jazz Organ 5 [GS]", "eeff757d-5be6-4881-b61f-096f392dc0fc", Gs) \
    X(JazOr6, "Jazz Organ 6 [GS]", "2123858d-c3c3-421b-8743-0c52f04d4b72", Gs) \
    X(ChoOr2, "Chorus Organ 2 [GS]", "54616798-3174-455f-a4fc-86e619cf209f", Gs) \
    X(OctOrg, "Octave Organ [GS]", "530b1c36-1e8d-4d94-ad4c-bb194428cf8c", Gs) \
    X(PeOrGs, "Percussive Organ [GS]", "8cc3fae1-874e-46d0-8957-13d44f9177d2", Gs) \
    X(PeO2Gs, "Percussive Organ 2 [GS]", "49d26813-b3b8-412d-84d0-9268b1c64702", Gs) \
    X(PerOr3, "Percussive Organ 3 [GS]", "c5f9eb56-71e4-48aa-b22d-ab6b63aa65a2", Gs) \
    X(PerOr4, "Percussive Organ 4 [GS]", "1beb0a62-3626-4407-aa35-dd2b16815d1a", Gs) \
    X(RotOr1, "Rotary Organ 1 [GS]", "659b014b-ffa7-4129-8ae8-9c8da1366ae2", Gs) \
    X(RoOrSl, "Rotary Organ Slow [GS]", "e55be1a4-378d-459f-8bd4-255def351f02", Gs) \
    X(RocOr1, "Rock Organ 1 [GS]", "1906a6a3-d096-49a1-af3a-338ddec1f854", Gs) \
    X(RocOr2, "Rock Organ 2 [GS]", "2e0032bf-30c1-4e88-aedd-93eb9046c7ef", Gs) \
    X(RoOrFa, "Rotary Organ Fast [GS]", "60cc58a9-3cdf-4a91-8d83-15477a9a2c93", Gs) \
    X(ChO2Gs, "Church Organ 2 [GS]", "5f9eb26a-3caf-48d6-8646-b107410b4a0e", Gs) \
    X(ChO3Gs, "Church Organ 3 [GS]", "90648637-d0a8-49ff-9aae-d6997347f55d", Gs) \
    X(OrFlGs, "Organ Flute [GS]", "ca228007-dce8-47e6-a37c-b24faf6f55c9", Gs) \
    X(TreFlu, "Tremolo Flute [GS]", "749203d0-f409-48e3-a2bd-7fd743ffc255", Gs) \
    X(TheOrg, "Theater Organ [GS]", "f2ac23f6-2ede-44b1-9b42-8dd0b32092c1", Gs) \
    X(WinOrg, "Wind Organ [GS]", "73902f39-4f0d-4a21-ba6b-79fa8814f19c", Gs) \
    X(PuOrGs, "Puff Organ [GS]", "418f8c56-3bc1-428e-8486-0db6246cf77d", Gs) \
    X(AccIta, "Accordion Italian [GS]", "c569ff72-8860-4c3b-b13d-bfa0675de012", Gs) \
    X(DisAcc, "Distortion Accordion [GS]", "e2c631bb-ba2d-4d5f-977e-5d2d28fc2453", Gs) \
    X(ChoAcc, "Chorus Accordion [GS]", "855bed7a-cdfc-4d86-97e3-9fcb66c43b20", Gs) \
    X(HarAcc, "Hard Accordion [GS]", "d13afd65-bd39-48af-9f60-9cc5f9364683", Gs) \
    X(SofAcc, "Soft Accordion [GS]", "2ae9f612-5d11-4faa-abc6-808145a2f980", Gs) \
    X(Haa2Gs, "Harmonica 2 [GS]", "c734fb5b-7dc8-4980-9fb1-4a7cbe26c958", Gs) \
    X(BHarBa, "B. Harp Basic [GS]", "a3932799-07b9-4eac-b2fd-74030cf0ad0d", Gs) \
    X(BHarSu, "B. Harp Suppl [GS]", "bd163290-675f-4864-b9b4-e010666c8257", Gs) \
    X(Bando2, "Bandoneon 2 [GS]", "10d4afc9-fc27-41ff-b484-2d372ca79ee5", Gs) \
    X(Bando3, "Bandoneon 3 [GS]", "fb51a60f-d9b1-4148-a2ed-d18fe5573a78", Gs) \
    X(UkulGs, "Ukulele [GS]", "7df2866e-204f-4aa4-806a-914387946955", Gs) \
    X(NyStGO, "Nylon String Guitar Overdriven [GS]", "2272f710-a4a8-4ad4-ae76-c705d0499cc6", Gs) \
    X(VelHar, "Velo Harmonics [GS]", "01934b2e-acdd-4c10-acf4-d99f228746d9", Gs) \
    X(NyStG2, "Nylon String Guitar 2 [GS]", "29622f0c-143e-4ad4-b82f-d3ba8bf0b6ab", Gs) \
    X(LeqGui, "Lequint Guitar [GS]", "788562f7-ea62-4ce6-ab0c-95093b493222", Gs) \
    X(SG12Gs, "12-String Guitar [GS]", "aad8c80c-eb1b-414a-9d6e-42a17e4b35de", Gs) \
    X(NyStSG, "Nylon + Steel String Guitar [GS]", "5ce2141f-3372-4d88-9da2-eead3f5e5ef9", Gs) \
    X(AtStSG, "Attack Steel String Guitar [GS]", "f0dcd482-3ca1-45af-beac-2e4f2459df51", Gs) \
    X(MandGs, "Mandolin [GS]", "d520ef35-3b6d-42ee-ae41-9a516c549722", Gs) \
    X(Mando2, "Mandolin 2 [GS]", "49185506-5a0c-4b10-8ab0-747847af51e7", Gs) \
    X(ManTre, "Mandolin Tremolo [GS]", "12992dc6-667f-4233-9968-35fa592e1da0", Gs) \
    X(StStG2, "Steel String Guitar 2 [GS]", "6258acc0-de46-466b-8097-02a12563e1b6", Gs) \
    X(StSGBS, "Steel String Guitar with Body Sound [GS]", "64d03a97-b894-4a87-b21e-a7da3efa4136", Gs) \
    X(MeGuGs, "Mellow Guitar [GS]", "05ed598d-d1bb-4fda-9697-12c593d43b28", Gs) \
    X(PeSGGs, "Pedal Steel Guitar [GS]", "765fa3cc-6793-4ded-9381-2e631e5830d3", Gs) \
    X(ClHaGu, "Clean Half Guitar [GS]", "61103134-800c-4ead-9a75-6745229e2996", Gs) \
    X(OpHaG1, "Open Hard Guitar 1 [GS]", "82945e62-8807-442d-b380-21a1ab1018c9", Gs) \
    X(OpHaG2, "Open Hard Guitar 2 [GS]", "9c8f28bf-91e2-4881-a196-2cd32bcb54dc", Gs) \
    X(StClGu, "Stratocaster Clean Guitar [GS]", "812be66e-0073-4b0b-9e7c-356577700f3e", Gs) \
    X(AtClGu, "Attack Clean Guitar [GS]", "1ef3ebb3-86ed-4956-afb1-4498e43eee84", Gs) \
    X(ChGuGs, "Chorus Guitar [GS]", "41241731-6c96-4e4d-b5f2-515a858beb44", Gs) \
    X(StChGu, "Stratocaster Chorus Guitar [GS]", "9e32509c-07d0-434d-a7c3-10c59dac67d6", Gs) \
    X(TeFrPi, "Telecaster Front Pick [GS]", "ff5a5809-2a31-48be-b334-96e890a81564", Gs) \
    X(TeRePi, "Telecaster Rear Pick [GS]", "768fd7a5-34e8-4d64-bf59-bb92bdac8eac", Gs) \
    X(TeClFf, "Telecaster Clean ff [GS]", "7d93a3eb-69d0-4553-ac5a-3e92cf0e3c17", Gs) \
    X(TelCl2, "Telecaster Clean 2: [GS]", "25658d81-117d-4aaa-bb28-e310db9cc075", Gs) \
    X(LePaRP, "Les Paul Rear Pick [GS]", "e3f78a9d-6c48-4644-a58a-9a1234901daf", Gs) \
    X(LePaR2, "Les Paul Rear 2 [GS]", "87abd3e9-5c4c-4357-9258-eab2fd46da75", Gs) \
    X(LePaRA, "Les Paul Rear Attack [GS]", "b929aabe-8d72-4958-9f5e-901d5b7d57b5", Gs) \
    X(MiTGGs, "Mid Tone Guitar [GS]", "47f3647b-16f7-44b0-935f-fdaa42107ac0", Gs) \
    X(ChuRua, "Chung Ruan [GS]", "29c5b9a3-9ba9-4b9d-9f05-9343b6174113", Gs) \
    X(ChuRu2, "Chung Ruan 2 [GS]", "5dd212a4-9dbd-40e9-9756-c882617fee65", Gs) \
    X(MuDGGs, "Muted Distortion Guitar [GS]", "d5867199-051f-4097-8ef6-92c146ba9ac0", Gs) \
    X(TeMuGu, "Telecaster Muted Guitar [GS]", "2d715568-2ea4-4a46-9851-41bcd5eb98d7", Gs) \
    X(FuPoGu, "Funk Pop Guitar [GS]", "7582bf6f-23fa-423f-89da-c2c986a960d2", Gs) \
    X(FuG2Gs, "Funk Guitar 2 [GS]", "dc7ddbc0-1a62-49ab-bb89-e4d458e33c04", Gs) \
    X(JaMaGs, "Jazz Man [GS]", "28a6164a-c532-4615-a6fc-360daa2b725d", Gs) \
    X(OveGu2, "Overdrive Guitar 2 [GS]", "6b03f025-7c07-456b-8267-016a53ef732c", Gs) \
    X(OveGu3, "Overdrive Guitar 3 [GS]", "650aadf1-e5f7-4ba9-b4b7-b50dd17a3994", Gs) \
    X(MoDrGu, "More Drive Guitar [GS]", "0ac7f9de-cd6c-4002-8c33-bad4670548a7", Gs) \
    X(GuPiGs, "Guitar Pinch [GS]", "d6cc6f23-a763-4d31-ad07-10acb0954961", Gs) \
    X(AtDrGu, "Attack Drive Guitar [GS]", "c3eb61b7-a9ff-4b2c-8e68-a794ea9e1faa", Gs) \
    X(LPOGs1, "Les Paul Overdrive Guitar [GS]", "a00184d0-3733-4d9a-98d3-d5ee61bd094e", Gs) \
    X(LPOGs2, "Les Paul Overdrive Guitar: [GS]", "757948de-cb1a-4cba-be9b-44b2864b9b89", Gs) \
    X(LePaHD, "Les Paul Half Drive [GS]", "3bac96f8-2296-4e31-ab45-7ac5767137d8", Gs) \
    X(LePHD2, "Les Paul Half Drive 2 [GS]", "020b9592-6519-46c1-86b9-3d5e972fd6a2", Gs) \
    X(LePaCh, "Les Paul Chorus [GS]", "14d1c2f4-e90c-4fb7-945b-31f110fbe502", Gs) \
    X(DiG2Gs, "Distortion Guitar 2 [GS]", "26b9fa66-6617-4d6e-b78c-213e86d4ea49", Gs) \
    X(DazGui, "Dazed Guitar [GS]", "7bbc3c6d-7103-481b-99f1-9630347f9cd3", Gs) \
    X(DiGuGs, "Distortion Guitar: [GS]", "fe044b3b-9d23-44dd-b92e-1e076211ce77", Gs) \
    X(DiFaGu, "Distortion Fast Guitar [GS]", "545998de-0d70-4b9f-89a3-2035679f5b58", Gs) \
    X(AttDis, "Attack Dist [GS]", "26d217c4-18a8-4ae2-b5de-55c93751558d", Gs) \
    X(FeGuGs, "Feedback Guitar [GS]", "c9ec5e48-84d0-4e46-b172-6977907d76f8", Gs) \
    X(FeG2Gs, "Feedback Guitar 2 [GS]", "5a7a5c79-ff0a-44e8-9218-2b0ca42b4ddc", Gs) \
    X(PowGui, "Power Guitar [GS]", "fe6b450a-f69f-485e-af2c-19057e8070ec", Gs) \
    X(PoG2Gs, "Power Guitar 2 [GS]", "1701845d-f806-48d3-8781-39248800328e", Gs) \
    X(Dis5th, "5th Distortion [GS]", "3b27dfa0-2cf6-4d0b-93b2-e418de97619d", Gs) \
    X(RoRhGu, "Rock Rhythm Guitar [GS]", "b36c3bb9-1df5-4419-883f-2f8e6ab74231", Gs) \
    X(RRG2Gs, "Rock Rhythm Guitar 2 [GS]", "df7ae2e5-6d36-4690-b724-958bee785d75", Gs) \
    X(DiRhGu, "Distortion Rhythm Guitar [GS]", "3df70db8-71ef-41bf-a649-a02c3c2f2e43", Gs) \
    X(GuFeGs, "Guitar Feedback [GS]", "d96295ee-8676-4e13-be91-ccd33bbe8360", Gs) \
    X(GuiFe2, "Guitar Feedback 2 [GS]", "4a6e8c03-af33-420c-87fd-780fa704771f", Gs) \
    X(AcGuHa, "Acoustic Guitar Harmonics [GS]", "b7bffe27-8c83-49f6-9661-9d3889dfd568", Gs) \
    X(ElBaHa, "Electric Bass Harmonics [GS]", "611587e7-a0c2-4a3b-8a88-9f9a58c4d009", Gs) \
    X(RocBas, "Rockabilly Bass [GS]", "e3c13abc-203a-4b61-8ff9-d51ba1a5e784", Gs) \
    X(WiAcBa, "Wild Acoustic Bass [GS]", "8dfa9aca-c486-4ae5-80a4-5da7099b717d", Gs) \
    X(AtAcBa, "Attack Acoustic Bass [GS]", "1eb1a9cf-f24d-47cd-9f1a-69c2d9cef567", Gs) \
    X(BasOHH, "Bass + OHH [GS]", "ffa7cf65-ade0-466a-9b6a-5fd2e32d04bf", Gs) \
    X(FinBa2, "Fingered Bass 2 [GS]", "96047196-6fa5-4f90-8428-a2aca58c027e", Gs) \
    X(JazBas, "Jazz Bass [GS]", "e07628c4-e4b4-40ac-8a5e-6e1adb17ea38", Gs) \
    X(JazBa2, "Jazz Bass 2 [GS]", "ccd5f79c-b495-41f8-9983-f9bfaf355e21", Gs) \
    X(RockBa, "Rock Bass [GS]", "aa141b68-2fda-411c-95dc-05e942be7d61", Gs) \
    X(HeaBas, "Heart Bass [GS]", "b6ed2e19-a47b-425c-ad37-637715e12bc1", Gs) \
    X(AttFin, "Attack Finger [GS]", "1475c672-07a2-42fc-8786-dc6d1c75e945", Gs) \
    X(FinSla, "Finger Slap [GS]", "e52e4cea-3da5-42ff-a035-62b665f82a5e", Gs) \
    X(ChJaBa, "Chorus Jazz Bass [GS]", "1380e7e6-3dc7-42c6-855c-0106d71924d5", Gs) \
    X(FiBaHa, "Fingered Bass/Harmonics [GS]", "7e024ca2-20a2-44fb-9c6f-fd5a1ea0cf09", Gs) \
    X(PicBa2, "Picked Bass 2 [GS]", "4ba52651-043c-4aa7-a7db-5c2f77b51730", Gs) \
    X(PicBa3, "Picked Bass 3 [GS]", "f7ccce25-fbbc-4ff1-8366-90cbcc314c41", Gs) \
    X(PicBa4, "Picked Bass 4 [GS]", "b4431630-ce17-4aa2-94b4-2c8b233ceb1e", Gs) \
    X(DouPic, "Double Pick [GS]", "304458fc-e81d-4b48-92b6-4eb4e3ccbe6f", Gs) \
    X(MuPBGs, "Muted Pick Bass [GS]", "7090dfea-2cad-4f0f-bc93-f4bdefa05c65", Gs) \
    X(PiBaHa, "Picked Bass/Harmonics [GS]", "259115f0-75fe-49b6-87a4-13eb2e9ac0a2", Gs) \
    X(FrB2Gs, "Fretless Bass 2 [GS]", "7e39a54c-1438-4aad-872b-180a73607cb6", Gs) \
    X(FrB3Gs, "Fretless Bass 3 [GS]", "b9b41fb6-eafe-459c-9164-1d65a14b2dfe", Gs) \
    X(FrB4Gs, "Fretless Bass 4 [GS]", "04ec0350-12ca-4c32-a650-17d6b80e0594", Gs) \
    X(SyFBGs, "Synth Fretless Bass [GS]", "fc90ac4a-da2f-4de6-b9a5-cc3b81a5aaea", Gs) \
    X(MrSmoo, "Mr.Smooth [GS]", "c7d71821-7380-480d-ac65-a6ca99c6324f", Gs) \
    X(WoFrBa, "Wood+Fretless Bass [GS]", "201c0272-5174-4b78-a383-62a436ca43ed", Gs) \
    X(SlaPop, "Slap Pop [GS]", "abd57cf5-bbf9-4a0c-9d65-4eb4029c3c73", Gs) \
    X(ReSlBa, "Resonant Slap Bass [GS]", "e0de673a-5b21-4ff2-9fa0-fcae89df986d", Gs) \
    X(UniSla, "Unison Slap [GS]", "f3c3d1ec-766c-4fd5-bd80-5165de456dff", Gs) \
    X(SlaBa3, "Slap Bass 3 [GS]", "a9b0578e-176e-4323-8bdc-7284e6b1bf43", Gs) \
    X(FMSBGs, "FM Slap Bass [GS]", "43ffbd29-fcc2-4442-bb52-30c852eaa817", Gs) \
    X(SyB101, "Synth Bass 101 [GS]", "6a2cbf0b-4a6b-4848-9181-a7d836383885", Gs) \
    X(CSBass, "CS Bass [GS]", "6ce016db-f480-4f04-b215-6d90bafb587a", Gs) \
    X(JP4Bas, "JP-4 Bass [GS]", "2c54a423-3833-4e7c-bdce-a640af7862fe", Gs) \
    X(JP8Bas, "JP-8 Bass [GS]", "8ace10b3-e644-4a56-a544-b193f799538a", Gs) \
    X(P5Bass, "P5 Bass [GS]", "ae167efd-04f0-4768-97c8-a2affe8d2deb", Gs) \
    X(JpmBas, "JPMG Bass [GS]", "f6acf8a8-90de-4145-8ab8-0e5aeac89dcb", Gs) \
    X(AcBaGs, "Acid Bass [GS]", "09742817-f989-480a-87dd-ef253b67bcce", Gs) \
    X(TB303B, "TB303 Bass [GS]", "4fa224f5-7e36-4c2f-b22c-d1629a2d2fe1", Gs) \
    X(TekBas, "Tekno Bass [GS]", "2c96da72-2873-40bd-a57b-6e8722bfbd7c", Gs) \
    X(T303B2, "TB303 Bass 2 [GS]", "38aa4967-0f78-430b-8e41-0522caafe3b3", Gs) \
    X(KiT303, "Kicked TB303 [GS]", "c3aa9a91-a3eb-44ca-9cdd-30a4ddf11c5e", Gs) \
    X(T303SB, "TB303 Saw Bass [GS]", "3597e669-5677-4663-9b84-c5d7455ee8b5", Gs) \
    X(Ru303B, "Rubber303 Bass [GS]", "83f0df40-635d-4e3b-ad56-1273d7d44ead", Gs) \
    X(Re303B, "Resonant 303 Bass [GS]", "707291e2-edba-43fd-9bd2-b6e5888a4087", Gs) \
    X(ReSHBa, "Resonant SH Bass [GS]", "12e10a68-a4c4-41c8-8af8-ea2256ea94c6", Gs) \
    X(TB303S, "TB303 Square Bass [GS]", "59d53287-b04e-4417-bd11-ad35d7ecbf73", Gs) \
    X(T303DB, "TB303 Distortion Bass [GS]", "d4b0276f-8776-4bd3-9a1a-f7607ad3fd9f", Gs) \
    X(ClBaGs, "Clavi Bass [GS]", "8aa86722-d2da-4d34-98ca-d88e8ea9c4ad", Gs) \
    X(HammGs, "Hammer [GS]", "ecaf0702-caf6-480a-b61e-341f7a1cdc12", Gs) \
    X(JunBas, "Jungle Bass [GS]", "effee1d9-dd11-4821-bd75-c0d8f2df3f92", Gs) \
    X(SqBaGs, "Square Bass [GS]", "bbe36dc7-a02c-48fd-a7e5-77718404a2ec", Gs) \
    X(SquBa2, "Square Bass 2 [GS]", "e040d59e-323c-442d-a003-c3c6261af0be", Gs) \
    X(ArpBas, "Arpeggio Bass [GS]", "641b4bb3-dd9b-40cd-986b-eafdf73564ea", Gs) \
    X(HiSaBa, "Hit & Saw Bass [GS]", "14fe3fdb-4161-4315-a1ce-508d55c77302", Gs) \
    X(RinBas, "Ring Bass [GS]", "60e1e5c8-7084-4743-bf2b-54fcb6656fdf", Gs) \
    X(AtSiBa, "Attack Sine Bass [GS]", "8f980e0f-cd18-454c-b549-fc41225c4843", Gs) \
    X(OBSiBa, "OB sine Bass [GS]", "a6a3d0b7-1a2d-4510-95a5-8554d1613f3e", Gs) \
    X(AuxBas, "Auxiliary Bass [GS]", "b05aeefe-e195-4a83-af1c-f863e5f2709e", Gs) \
    X(SDB303, "303 Square Distortion Bass [GS]", "eaeca694-aa99-45ef-8fff-76c5eeea8c3a", Gs) \
    X(SD3032, "303 Square Distortion Bass 2 [GS]", "aa4ca1b9-9d88-4fd9-9c53-beff80267b35", Gs) \
    X(SD3033, "303 Square Distortion Bass 3 [GS]", "7de0800f-19e1-456b-81e1-78b404025bd7", Gs) \
    X(SqR303, "303 Square Rev [GS]", "445daa3d-5a61-4333-a7fe-44cbc531aa69", Gs) \
    X(Teebee, "TeeBee [GS]", "d6310b3e-49b8-4259-bcbb-9977a9c46730", Gs) \
    X(SyB201, "Synth Bass 201 [GS]", "ac0b03a1-0c62-4827-9f80-357f2466404b", Gs) \
    X(ModBas, "Modular Bass [GS]", "4c0385d1-f696-4fcd-9077-1b9bf504e25d", Gs) \
    X(SeqBas, "Seq Bass [GS]", "9fc6c7a3-f454-4d1d-999b-3dc2f1a7f818", Gs) \
    X(MGBass, "MG Bass [GS]", "12fea853-25b5-4d11-81b7-efa942f8c594", Gs) \
    X(MgOcB1, "Mg Octave Bass 1 [GS]", "de2389be-f071-4833-9dde-4fc43724c786", Gs) \
    X(MGOcB2, "MG Octave Bass 2 [GS]", "e55d1887-f9c7-41b3-b178-d3c226274f23", Gs) \
    X(MGBlBa, "MG Blip Bass: [GS]", "8a6893b6-067c-492e-8a0a-c8fff7bfde1b", Gs) \
    X(BeFMBa, "Beef FM Bass [GS]", "930486b0-c4ed-4bd2-a49e-f9e2c5724572", Gs) \
    X(DelBas, "Delay Bass [GS]", "5e0abeb5-21c9-441a-ba88-bc8301a63a3f", Gs) \
    X(XWiBGs, "X Wire Bass [GS]", "1ff4907d-52dd-42f8-96b5-804dac0df5f0", Gs) \
    X(WirBas, "WireStr Bass [GS]", "2fcac225-ec4d-49ac-90e2-ef4a2bb64cb1", Gs) \
    X(BliBas, "Blip Bass: [GS]", "7652b70b-f06f-4c64-b014-3edceb932cf3", Gs) \
    X(RubBa1, "Rubber Bass 1 [GS]", "10c8db95-9479-4568-9ac6-a701577cf5e9", Gs) \
    X(SyBeBa, "Synth Bell Bass [GS]", "bcc19150-9e07-4ee6-a257-ca5f97f7918a", Gs) \
    X(OddBas, "Odd Bass [GS]", "c9cffd82-970b-43ed-8b73-09a5ccd1deec", Gs) \
    X(RubBa2, "Rubber Bass 2 [GS]", "8c7126d4-acb1-4c09-82f4-23a244362fa4", Gs) \
    X(S101B1, "SH101 Bass 1 [GS]", "b84c68b2-e24e-45b7-b253-911671a28bb6", Gs) \
    X(S101B2, "SH101 Bass 2 [GS]", "517e7137-8e3c-4a39-b711-da2d8c6269f3", Gs) \
    X(SmBaGs, "Smooth Bass [GS]", "9857e9b1-0857-4bc2-b423-2f72173c0cf6", Gs) \
    X(S101B3, "SH101 Bass 3 [GS]", "5138ebd7-d6eb-460d-89c6-bff6421a22f3", Gs) \
    X(SpiBas, "Spike Bass [GS]", "7cb8cc16-41f2-4754-9a11-bc1a305dbd67", Gs) \
    X(HouBas, "House Bass: [GS]", "fbb4cd15-1fb8-45a5-858c-73080a5f41aa", Gs) \
    X(KGBass, "KG Bass [GS]", "14d5de24-0520-4661-9473-c072f42c76c5", Gs) \
    X(SynBas, "Sync Bass [GS]", "c67aacf8-8ccf-42fd-a32a-3eb05e717790", Gs) \
    X(MG5tBa, "MG 5th Bass [GS]", "35a78036-dc58-49b1-a839-35a214f581b7", Gs) \
    X(RNDBas, "RND Bass [GS]", "5808b641-fb6d-4236-92b5-1d040ec9ab7d", Gs) \
    X(WoMGBa, "Wow MG Bass [GS]", "2c9cc49f-4dd7-462e-87d3-316ab7f3168b", Gs) \
    X(BubBas, "Bubble Bass [GS]", "6be1e797-d422-40c3-8b9d-185df0e61ff1", Gs) \
    X(AtPuGs, "Attack Pulse [GS]", "6de18f1a-22cd-49c7-9657-aafb1ed5281a", Gs) \
    X(SyBas2, "Sync Bass 2 [GS]", "9ee7dae3-5e0d-44aa-99cc-b13214a7533b", Gs) \
    X(PuMiBa, "Pulse Mix Bass [GS]", "f6487e85-bd44-4ebc-85cc-5b85460a762d", Gs) \
    X(MGDiBa, "MG Distortion Bass [GS]", "a270f154-ae0b-4af3-b2c9-54542f9a13ff", Gs) \
    X(SeqBa2, "Seq Bass 2 [GS]", "d03f41ba-b49c-4fb5-9435-245006dadf7d", Gs) \
    X(Bas3rd, "3rd Bass [GS]", "443e2f9c-7685-4506-aaa6-0377cdab5095", Gs) \
    X(MGOcBa, "MG Octave Bass [GS]", "801d9858-cba5-4538-97c5-56e9031ae56f", Gs) \
    X(SlEnBa, "Slow Env Bass [GS]", "11f9203a-4eca-4b02-a87b-44f308e37877", Gs) \
    X(MilBas, "Mild Bass [GS]", "8f599b48-2a8c-4a6c-af95-5e0bd3dab07c", Gs) \
    X(DiEnBa, "Distortion Env Bass [GS]", "77c2b846-282f-4639-9077-2dee5d879362", Gs) \
    X(MGLiBa, "MG Light Bass [GS]", "34f85e0b-5f81-436c-83e6-d57ea6368dd0", Gs) \
    X(DiSyBa, "Distortion Synth Bass [GS]", "ff7d3373-7e0b-4b4f-9692-3013caaf8ee6", Gs) \
    X(RisBas, "Rise Bass [GS]", "555bed09-9d94-461f-a2da-97ed9340f8b6", Gs) \
    X(CybBas, "Cyber Bass [GS]", "a4f377c7-bea6-4772-9928-aed7fa7fe5e2", Gs) \
    X(VioAtt, "Violin Attack: [GS]", "4983afe1-2420-47e4-a2a0-46482d3f2f4d", Gs) \
    X(SlViGs, "Slow Violin [GS]", "81c55058-47e2-44e9-ad0c-4ed159dc6e9b", Gs) \
    X(ViolAt, "Viola Attack: [GS]", "e9246eb7-8659-4551-a895-59478da31146", Gs) \
    X(CelAtt, "Cello Attack: [GS]", "c1fd63e5-58a4-460f-95a0-139b94c48421", Gs) \
    X(TrStSy, "Tremolo Strings Synth [GS]", "f1fa117b-ae76-4f57-a90c-ad7ffe0d7671", Gs) \
    X(SlTSGs, "Slow Tremolo Strings [GS]", "fb774316-142f-459c-b676-9fb0d92b994b", Gs) \
    X(SuStGs, "Suspense Strings [GS]", "f425d54b-8ccc-4e14-8e4c-6be0cfeb30e1", Gs) \
    X(SusSt2, "Suspense Strings 2 [GS]", "9ec51d37-5176-42dc-ae6c-66d4aad36219", Gs) \
    X(VcCoPS, "Vcs & Contrabass Pizzicato Strings [GS]", "5d283d29-b1e4-4e80-aa4b-40f62cad6d6a", Gs) \
    X(ChPiSt, "Chamber Pizzicato Strings [GS]", "abb61b8d-39e0-4729-bb20-930994f7bf46", Gs) \
    X(SyPiSt, "Synth Pizzicato Strings [GS]", "7dfb253f-17d0-41e2-86aa-7ec4b5f024de", Gs) \
    X(SolPiz, "Solo Pizzicato [GS]", "6e6482b5-d6d0-4bdd-a201-cf1ff3532b4a", Gs) \
    X(SolSpi, "Solo Spiccato [GS]", "39ede03e-6866-4ca4-a1ad-3eba4177857b", Gs) \
    X(StrSpi, "Strings Spiccato [GS]", "ebd8122b-00ca-4962-a8ff-e09e478c1014", Gs) \
    X(HarStr, "Harp + Strings [GS]", "8d7e44b9-ae5a-409e-9d52-7dc71503831b", Gs) \
    X(HarSyn, "Harp Synth [GS]", "f37f6a74-2b88-4988-873d-0835ce802218", Gs) \
    X(UilHar, "Uilleann Harp [GS]", "9a052ef8-b1ea-4646-8733-857f057a4883", Gs) \
    X(SynHar, "Synth Harp [GS]", "acd672a4-a2e8-48dd-b3ed-be3b9dbb799c", Gs) \
    X(YaQiGs, "Yang Qin [GS]", "0bae67d7-e438-4449-9376-cac86d22a521", Gs) \
    X(YanQi2, "Yang Qin 2 [GS]", "89814371-b368-47a7-bfc4-37f67012c894", Gs) \
    X(SyYaQi, "Synth Yang Qin [GS]", "5a8bc0dd-36b1-4722-86f5-f17c704e5a53", Gs) \
    X(BriStr, "Bright Strings: [GS]", "128e4b24-6e52-491a-b5ff-81f74f7a5399", Gs) \
    X(ChaStr, "Chamber Strings [GS]", "30ed737f-3e13-4e67-88fa-f6f042475628", Gs) \
    X(CeSeGs, "Cello section [GS]", "3fac620f-dfd8-4ad9-ac37-a5ddbe0c7040", Gs) \
    X(BriSt2, "Bright Strings 2 [GS]", "d6e03bda-1909-45be-be69-6a33a4df9c88", Gs) \
    X(BriSt3, "Bright Strings 3 [GS]", "d3f930df-ca0f-4bb3-82a3-88373cf80036", Gs) \
    X(QuaStr, "Quad Strings [GS]", "e4505660-e2b4-40d8-9fe6-b3da619a4a21", Gs) \
    X(MilStr, "Mild Strings [GS]", "f8379fbb-0025-4040-9d93-b9d74b1cf066", Gs) \
    X(Orches, "Orchestra [GS]", "f773fda5-fc74-4245-9018-2d56863c7ec5", Gs) \
    X(Orche2, "Orchestra 2 [GS]", "868b33b2-da41-49c3-8249-a1ad1e31c354", Gs) \
    X(TrOrGs, "Tremolo Orchestra [GS]", "864c40fb-e9f8-422d-809f-5199850dcd71", Gs) \
    X(ChStGs, "Choir Strings [GS]", "603272e8-7ee7-4336-afe3-72bb7c7fc2b9", Gs) \
    X(StrHor, "Strings + Horn [GS]", "2c1c2bd8-548d-4704-9e61-047b11cb5afa", Gs) \
    X(StrFlu, "Strings + Flute [GS]", "b61ae100-3070-49b8-a68d-6d16ad016798", Gs) \
    X(ChoSt2, "Choir Strings 2 [GS]", "6a975cf1-1a7c-4fe9-aa1d-f0b1615f3b9f", Gs) \
    X(ChoSt3, "Choir Strings 3 [GS]", "451edf71-d8f9-4d4c-89a6-a39ff951aebe", Gs) \
    X(SynStr, "Synth Strings [GS]", "3923fe97-16b4-419b-b6b9-e480b7d483b7", Gs) \
    X(SyS2Gs, "Synth Strings 2 [GS]", "57edbd49-671a-4901-ad86-51bf9f1a9412", Gs) \
    X(SS3Gs1, "Synth Strings 3 [GS 1]", "25561500-bb48-43b0-8473-52b9a1455473", Gs) \
    X(Orche3, "Orchestra 3 [GS]", "572139f2-d289-488f-924d-e8d875bd9651", Gs) \
    X(Orche4, "Orchestra 4 [GS]", "5d0dcff9-0f8b-4b7d-af66-8ae829fd160e", Gs) \
    X(VelStr, "Velo Strings [GS]", "92f3418d-4413-4784-8bde-ceab7f7437c1", Gs) \
    X(OctSt1, "Octave Strings 1 [GS]", "7c9688a9-c418-4ac1-93c7-bacfca71bfe3", Gs) \
    X(OctSt2, "Octave Strings 2 [GS]", "8d8b65f5-9719-4265-ad27-1d9e4a2b89bc", Gs) \
    X(CoSeGs, "Contrabass Section [GS]", "fc392528-3db9-4a60-ab9c-6ed26de2e14f", Gs) \
    X(St60Gs, "60s Strings [GS]", "e5c1173a-86f2-4213-abe1-2ab5053b8c02", Gs) \
    X(SloSt2, "Slow Strings 2 [GS]", "d87c412a-47e8-42b8-b43e-f5b31de255ae", Gs) \
    X(SloSt3, "Slow Strings 3 [GS]", "e203c2d4-b00d-4f39-948b-d259d1a936cd", Gs) \
    X(LeStGs, "Legato Strings [GS]", "c5621b6b-79e2-4d13-916c-8e72d3bc2982", Gs) \
    X(WaStGs, "Warm Strings [GS]", "ccb5ed18-6605-4967-acd2-d33b1f789955", Gs) \
    X(SySlSt, "Synth Slow Strings [GS]", "bb13c620-6e68-45e4-91fa-922ac811bf18", Gs) \
    X(SySlS2, "Synth Slow Strings 2 [GS]", "88298d74-6812-4acc-976b-07e8ca10e486", Gs) \
    X(SyStCh, "Synth Strings + Choir [GS]", "0560f822-ced1-41a1-9ae3-e0bd8a7a66b0", Gs) \
    X(SyStC2, "Synth Strings + Choir 2 [GS]", "e011ae4b-4969-4a06-8bee-d0c1e05d0fce", Gs) \
    X(OBStri, "OB Strings [GS]", "4f6dd928-0b2c-4c54-bef9-f115218c7426", Gs) \
    X(StaStr, "Stack Strings [GS]", "b1486d1f-e278-4588-b117-d9c9484c8762", Gs) \
    X(JPStri, "JP Strings [GS]", "01982395-88bd-41d2-b860-2353acf7eaa8", Gs) \
    X(ChoStr, "Chorus Strings [GS]", "dfe4ba10-8b34-4d3a-9d11-a1d9bc18df36", Gs) \
    X(SS3Gs2, "Synth Strings 3 [GS 2]", "a75e1051-297e-49d7-aeb7-9cd89683dd4a", Gs) \
    X(SyS4Gs, "Synth Strings 4 [GS]", "eb6e5611-1cd3-4428-b5f6-cb2319aebb13", Gs) \
    X(SynSt6, "Synth Strings 6 [GS]", "9d0ece75-c9cb-4921-bcc0-0216cb998134", Gs) \
    X(SynSt7, "Synth Strings 7 [GS]", "0be08d5b-ed31-4444-897c-2767e22f08d7", Gs) \
    X(LofStr, "LoFi Strings [GS]", "8b8fa633-ef61-45b6-9fbe-00a843929b54", Gs) \
    X(HigStr, "High Strings [GS]", "ed81e2ed-dddf-441c-88ae-2716b83d12bf", Gs) \
    X(HybStr, "Hybrid Strings [GS]", "ac8ca595-0369-4ae3-a7d5-82ba49e99630", Gs) \
    X(TroStr, "Tron Strings [GS]", "ea5ea270-0c4f-43fc-a28e-a4ba36fea14a", Gs) \
    X(NoiStr, "Noiz Strings [GS]", "20b25f80-ddcf-4626-90c2-e5305c5fa798", Gs) \
    X(SyS5Gs, "Synth Strings 5 [GS]", "81fb9c0b-8bb4-4bb7-aa68-8f6af17ca391", Gs) \
    X(JunStr, "JUNO Strings [GS]", "79010561-305d-481d-aaba-18ffeb772d62", Gs) \
    X(FilOrc, "Filtered Orch [GS]", "d4ec48ad-ff2f-49a0-b40a-ea3cae7fb337", Gs) \
    X(JPSaSt, "JP Saw Strings [GS]", "0a69ff6b-0d17-475b-83ee-1948723803fe", Gs) \
    X(HybSt2, "Hybrid Strings 2 [GS]", "8cb6e149-8726-4ba5-8705-7069d8d3d695", Gs) \
    X(DisStr, "Distortion Strings [GS]", "6c1640e5-82b5-4ba1-9876-1472f115569f", Gs) \
    X(JuFuSt, "JUNO Full Strings [GS]", "e74438e7-b37c-412a-aa65-7e128d1d2507", Gs) \
    X(AirStr, "Air Strings [GS]", "4b0cef05-5016-4652-b4de-eee54c31ee52", Gs) \
    X(AtSySt, "Attack Synth Strings [GS]", "c702893c-107c-4823-bb08-2b173e00bca8", Gs) \
    X(StrStr, "Straight Strings [GS]", "dbc3a8ba-7280-45ad-944e-b59ee7aaee39", Gs) \
    X(SyChAa, "Synth Choir Aahs [GS]", "64db0c8a-cf1a-4816-8585-404b4c45c142", Gs) \
    X(MelCho, "Melted Choir [GS]", "380a01ef-6e9d-4fae-8bdb-7bfd7cd2d76f", Gs) \
    X(ChuCho, "Church Choir [GS]", "9e3a65c8-9c77-43a9-b6d5-83b9b9a290a5", Gs) \
    X(BoyCh1, "Boys Choir 1 [GS]", "dde7d54d-fb45-4716-b878-d089bd863c11", Gs) \
    X(BoyCh2, "Boys Choir 2 [GS]", "21b49249-ae70-43af-851d-4500776b8df8", Gs) \
    X(SyBoCh, "Synth Boys Choir [GS]", "da1e5938-0d9c-4f99-acd2-af90c7d152b2", Gs) \
    X(RicCho, "Rich Choir [GS]", "e27811d6-ed70-401d-951e-aa65ea9931d3", Gs) \
    X(ChoHah, "Choir Hahs [GS]", "d27863de-6c00-481d-97af-bf7431fb470e", Gs) \
    X(ChoLah, "Chorus Lahs [GS]", "dd2188ac-a57c-4e46-8c5b-af7042d2b034", Gs) \
    X(ChoAa2, "Chorus Aahs 2 [GS]", "b7c4264c-8e0d-4434-9065-337435b1bf73", Gs) \
    X(MaAaSt, "Male Aah + Strings [GS]", "ce1acfb3-1ee2-4ac2-84a3-b9c1903ba70d", Gs) \
    X(ChoOoh, "Chorus Oohs [GS]", "a951a3f9-b27f-4be7-9092-030d6f1c9173", Gs) \
    X(VoiOo2, "Voice Oohs 2 [GS]", "d5893371-c432-4f90-8308-382707ad4d47", Gs) \
    X(ChoOo2, "Chorus Oohs 2 [GS]", "96efa44e-920a-4857-b229-c1af6915d169", Gs) \
    X(OoCoM7, "Oohs Code Maj7 [GS]", "8431df8b-1b2d-47eb-877f-4792fe9e151a", Gs) \
    X(OoCoS4, "Oohs Code Sus4 [GS]", "1eba32a0-0734-42da-93b9-a8c97af0e7bd", Gs) \
    X(JazSca, "Jazz Scat [GS]", "37b6049f-dcaf-4e4b-9cd0-cd451a8d1f44", Gs) \
    X(VoiDah, "Voice Dahs [GS]", "cc6f95f8-2f93-4335-9286-bbac23e2069d", Gs) \
    X(JaVoDa, "Jazz Voice Dat [GS]", "16fafa90-3c4b-4803-9629-f0ff17a01757", Gs) \
    X(JaVoBa, "Jazz Voice Bap [GS]", "f5145c6d-8cd4-4b6f-a090-25080ef71326", Gs) \
    X(JaVoDo, "Jazz Voice Dow [GS]", "a7d4be41-c730-460e-aefd-85b72026124b", Gs) \
    X(JaVoTh, "Jazz Voice Thum [GS]", "644f3f5e-09f5-4935-9c1c-45ee960b141d", Gs) \
    X(VoLaFe, "Voice Lah Female [GS]", "e548b202-58a3-4ba3-a6a6-4bb457af789a", Gs) \
    X(ChLaFe, "Chorus Lah Female [GS]", "1a2d38d2-6eff-481a-b604-6d38f3a50bb2", Gs) \
    X(VoLuFe, "Voice Luh Female [GS]", "35ca6492-146d-470e-9f99-d8c22494e0d8", Gs) \
    X(ChLuFe, "Chorus Luh Female [GS]", "a00fbe5f-9ff7-4b79-8c26-d3fdfba21d19", Gs) \
    X(VoiLaF, "Voice Lan Female [GS]", "da555dca-bddd-492a-93db-dff455086485", Gs) \
    X(ChoLaF, "Chorus Lan Female [GS]", "1cac9379-6d02-4514-baac-7efdfcaab45e", Gs) \
    X(VoAaFe, "Voice Aah Female [GS]", "653920f5-a039-4b54-895f-2406614ad12e", Gs) \
    X(VoUuFe, "Voice Uuh Female [GS]", "be35f048-87d9-45e6-a117-9240b0602827", Gs) \
    X(FeLaLa, "Female Lah & Lan [GS]", "f4095555-20cc-450f-ad55-a7cde098d1a2", Gs) \
    X(VoWaMa, "Voice Wah Male [GS]", "c413d4e0-4abc-4cfd-94f8-1add24bf8481", Gs) \
    X(ChWaMa, "Chorus Wah Male [GS]", "610922f5-053d-4fa0-a8e0-96afcd000cc7", Gs) \
    X(VoWoMa, "Voice Woh Male [GS]", "1824e0ff-5413-47c8-8122-e1cd64414ee7", Gs) \
    X(ChWoMa, "Chorus Woh Male [GS]", "91380361-4e90-4749-8d1e-904e74f92801", Gs) \
    X(VoAaMa, "Voice Aah Male [GS]", "a556d776-d9df-4875-b15b-717ee8bf07bd", Gs) \
    X(VoOoMa, "Voice Ooh Male [GS]", "5ebbfe88-ac06-48a5-9411-fd630a1b3f62", Gs) \
    X(HummGs, "Humming [GS]", "8ff5ffea-10b5-4583-8f57-bad1e1a0c407", Gs) \
    X(SynVo2, "Synth Vox 2 [GS]", "23b8d13c-11f1-442b-9148-a61637d60ec0", Gs) \
    X(SynVo3, "Synth Vox 3 [GS]", "00ee0fc0-3990-4680-9c35-58322610a775", Gs) \
    X(SynVoi, "Synth Voice [GS]", "b6549911-4062-4d62-9f7c-26ae3eb7fe9b", Gs) \
    X(SilNig, "Silent Night [GS]", "db1dcf9e-c578-4b91-8eb7-e125aadfe606", Gs) \
    X(SyV2Gs, "Synth Voice 2 [GS]", "f05826f5-7e6a-431b-8e23-5386a2e76c5b", Gs) \
    X(VP330C, "VP330 Choir [GS]", "ead33ae9-e564-43e5-9869-49f1910183c2", Gs) \
    X(VinCho, "Vinyl Choir [GS]", "a43c0dff-9eb5-4a4f-9b90-e695c141aae6", Gs) \
    X(JX8PVo, "JX8P Vox [GS]", "2b731f8b-a467-4e21-a2d2-76cc9aad95ec", Gs) \
    X(AnVoGs, "Analog Voice [GS]", "cc7f36b0-591e-49b0-acd4-8600f59a914f", Gs) \
    X(BaHiGs, "Bass Hit [GS]", "0b524ac0-fdf0-479a-aaad-1b71ef982bd8", Gs) \
    X(Hi6tGs, "6th Hit [GS]", "33d4c245-4d97-4717-bf25-4925ebeb4a7b", Gs) \
    X(EuHiGs, "Euro Hit [GS]", "ad19f621-e9a1-4eb8-8372-fa2d22bfef6b", Gs) \
    X(ImpHit, "Impact Hit [GS]", "b20dd8db-deec-44cc-b936-8e1e58681a7b", Gs) \
    X(PhiHit, "Philly Hit [GS]", "7230bcb5-b48a-438f-833b-efa3a552420f", Gs) \
    X(DoHiGs, "Double Hit [GS]", "0801006d-3ce8-4469-a8f2-4eaa33916be7", Gs) \
    X(PerHit, "Percussion Hit [GS]", "ce037e07-3fe1-4dd4-8e21-629f95db6e8e", Gs) \
    X(ShoWav, "Shock Wave [GS]", "e33291ca-f0bb-4e03-9f1b-71aad97762e2", Gs) \
    X(BouHit, "Bounce Hit [GS]", "05881b19-bf19-48ca-bbe4-2b35c68ef581", Gs) \
    X(DriHit, "Drill Hit [GS]", "8540be56-e9b5-4663-935f-715801a90f8d", Gs) \
    X(ThrHit, "Thrill Hit [GS]", "5c13da27-39c8-4760-94bb-df66a05623b6", Gs) \
    X(LoFiRa, "Lo Fi Rave [GS]", "18878b19-a4b0-4966-9a7a-962fa2d08050", Gs) \
    X(TecHit, "Techno Hit [GS]", "7a93ddc8-9c6a-43ad-90a4-9754c8bbb7a8", Gs) \
    X(DisHit, "Distortion Hit [GS]", "13b0eb9a-3db2-4918-87ea-3efc1da4d8b0", Gs) \
    X(BamHit, "Bam Hit [GS]", "d66102b3-1b47-4970-beb0-3e8e21d9cc6b", Gs) \
    X(BitHit, "Bit Hit [GS]", "a2fc3766-7fe6-4783-b114-dbead0b978fa", Gs) \
    X(BimHit, "Bim Hit [GS]", "91da5647-dc55-42e6-bba0-968d7e89721e", Gs) \
    X(TechHi, "Technorg Hit [GS]", "5ddbfd77-5657-4f04-8749-07b499ee7024", Gs) \
    X(RavHit, "Rave Hit [GS]", "eab86ed5-3ec2-44e3-bbac-fe94fb62b3c9", Gs) \
    X(StrHit, "Strings Hit [GS]", "611b9eb6-0b7e-406d-a2b9-7a8be0ccaf1c", Gs) \
    X(StaHit, "Stack Hit [GS]", "9b9e5365-8790-44e7-8cf8-799e73f92483", Gs) \
    X(IndHit, "Industry Hit [GS]", "99c48638-338a-4bdf-96ca-a06bbbe52dd3", Gs) \
    X(ClaHit, "Clap Hit [GS]", "b8d6e7fc-616a-49d2-a2e9-71269a99cfaf", Gs) \
    X(Tru2Gs, "Trumpet 2 [GS]", "68da9695-e848-49c5-98db-5393529aa631", Gs) \
    X(TrumGs, "Trumpet: [GS]", "00ebbadf-54b0-44c4-9a48-416a1a1ff56c", Gs) \
    X(DaTrGs, "Dark Trumpet [GS]", "0ca77c6a-d5d6-4c8f-ae9f-b3ce4fdc323a", Gs) \
    X(TruNoi, "Trumpet & Noise [GS]", "0fddffdf-84cc-4c6c-9c09-846a944face4", Gs) \
    X(FlHoGs, "Flugel Horn [GS]", "781b0217-14f6-4891-9d1f-41685051bfa0", Gs) \
    X(Tru4th, "4th Trumpets [GS]", "5a0963c4-65d9-4b0c-85c2-5b45b1776960", Gs) \
    X(BrTrGs, "Bright Trumpet [GS]", "18614b7d-368a-4cbf-820d-640fbad49124", Gs) \
    X(WaTrGs, "Warm Trumpet [GS]", "f1c89cf7-ba88-4d3b-ac56-96a2d51e50ef", Gs) \
    X(WarTr2, "Warm Trumpet 2 [GS]", "35f3c47b-c7f2-4687-9994-85dc4e07367e", Gs) \
    X(TwiTru, "Twin Trumpet [GS]", "21c4e72b-fde6-4772-bd24-675d605dda6c", Gs) \
    X(SyTrGs, "Synth Trumpet [GS]", "09cba527-23f1-4ae6-b913-3282f57c3238", Gs) \
    X(Tro2Gs, "Trombone 2 [GS]", "8eec5c2e-c613-4935-86ff-df6bc1a58b74", Gs) \
    X(TwiTro, "Twin Trombones [GS]", "5559eafc-cdb2-4302-b825-879b88292230", Gs) \
    X(TroTub, "Trombones & Tuba [GS]", "e2e70ba5-f437-474a-a07c-5afd36e240e1", Gs) \
    X(BriTGs, "Bright Trombone [GS]", "f6559f67-b8db-4daf-88a7-b31d7aa3f421", Gs) \
    X(BasTro, "Bass Trombone [GS]", "4a105da7-8acd-41a4-8c24-c3d94ee10691", Gs) \
    X(EuphGs, "Euphonium [GS]", "167b5bc2-48cd-49ad-a265-d8030de8a849", Gs) \
    X(Tub2Gs, "Tuba 2 [GS]", "88e50517-2ebc-4e57-8baf-95ef1556a964", Gs) \
    X(TubHor, "Tuba + Horn [GS]", "8002f386-db12-4a88-b052-f59898ca6ab8", Gs) \
    X(CuMuTr, "Cup Muted Trumpet [GS]", "1904a014-11d9-4005-affd-74f9b096bb49", Gs) \
    X(MuT2Gs, "Muted Trumpet 2 [GS]", "d8c03ba8-7d92-4f6c-84c7-77d6038bef9c", Gs) \
    X(MutTr3, "Muted Trumpet 3 [GS]", "7873a750-371a-426c-b276-ff1634bf8025", Gs) \
    X(MutHor, "Muted Horns [GS]", "c720cd5f-853d-4591-867b-7ddd86e976f8", Gs) \
    X(FrH2Gs, "French Horn 2 [GS]", "b4994c26-e68d-430a-89e2-c712b3a4fe27", Gs) \
    X(HorOrc, "Horn + Orchestra [GS]", "c4101d5c-bc80-467c-8c51-92a430960af3", Gs) \
    X(WiFrHo, "Wide French Horns [GS]", "bc8c2571-f0b3-4c97-9103-6914cda9c539", Gs) \
    X(FrHoSl, "French Horn Slow: [GS]", "9469c1a1-7863-475e-bf41-db19ec801bfc", Gs) \
    X(DuaHor, "Dual Horns [GS]", "028b7f53-bd79-4f1d-ad2d-c865bb64a7e7", Gs) \
    X(SyHoGs, "Synth Horn [GS]", "c8bbbb07-d9d6-4492-afa7-2f99d02862bf", Gs) \
    X(FrHoRi, "French Horn Rip [GS]", "65fffbba-4e37-4a8e-990f-61494d0e0f74", Gs) \
    X(BraFor, "Brass Fortissimo [GS]", "fce116a7-f1a9-4bcc-a111-1dc7868cea91", Gs) \
    X(BonSec, "Bones Section [GS]", "c5099213-1a41-4935-bf67-2dfb3d31a93c", Gs) \
    X(SyBrFo, "Synth Brass Fortissimo [GS]", "a959db25-caab-48b8-9757-802627f4830a", Gs) \
    X(QuaBr1, "Quad Brass1 [GS]", "2c667a28-b763-4dfe-b1db-7c19669d3e2c", Gs) \
    X(QuaBr2, "Quad Brass2 [GS]", "e89fa32a-a745-400d-92f0-36b0e003ea69", Gs) \
    X(Brass2, "Brass 2 [GS]", "3f3f0d89-a8c4-4367-b583-255df92161e8", Gs) \
    X(Brass3, "Brass 3 [GS]", "1b8d9c53-2740-420b-ab8a-8b4e4fcf9020", Gs) \
    X(BraSfo, "Brass Sforzando [GS]", "472e8634-0d64-4095-a8c1-bd3d2cea8968", Gs) \
    X(BraSf2, "Brass Sforzando 2 [GS]", "973b8149-bea1-472d-bf58-8d02391dff9b", Gs) \
    X(FaPoBr, "Fat Pop Brass [GS]", "afe759e0-d68d-4091-abb0-aea9422e1a0e", Gs) \
    X(BrFaGs, "Brass Fall [GS]", "e270ca17-6dba-43f8-89ec-0d275aa22358", Gs) \
    X(TruFal, "Trumpet Fall [GS]", "0ad67ad0-c305-4e31-81ee-4a144991c93f", Gs) \
    X(OcBrGs, "Octave Brass [GS]", "660808db-687e-4fe1-a757-a115a422a6eb", Gs) \
    X(BraRee, "Brass + Reed [GS]", "802cfb33-837e-4cc9-a98d-5b38cdeaad40", Gs) \
    X(FatRee, "Fat + Reed [GS]", "5e7b809c-3781-4c93-9153-95bb651e0a5b", Gs) \
    X(OrcBra, "Orchestra Brass [GS]", "7dbf6116-71f3-4f95-8d6e-fca98e888431", Gs) \
    X(OrcBr2, "Orchestra Brass 2 [GS]", "6cc6ca9d-8194-4453-9c66-5e640e031b8d", Gs) \
    X(SeFaPB, "Section Fat Pop Brass [GS]", "c25d9915-68fc-4ac6-96fa-ba0ce962b8e7", Gs) \
    X(SeOrBr, "Section Orchestra Brass [GS]", "24cef450-2567-4810-8bb9-53829faa455c", Gs) \
    X(SeOrB2, "Section Orchestra Brass 2 [GS]", "ccd932dd-4309-4576-878e-7b5988a0e0ee", Gs) \
    X(SeOrB3, "Section Orchestra Brass 3 [GS]", "221fac06-bc85-4c0c-953f-4a3e78ab3fd7", Gs) \
    X(JunBra, "JUNO Brass [GS]", "4bcf6e24-2a3e-4281-a69c-60c4d466ee94", Gs) \
    X(StaBra, "Stack Brass [GS]", "3700084e-c716-401c-9cd4-18532ec87a44", Gs) \
    X(SH5Bra, "SH-5 Brass [GS]", "6571676b-1a36-4dfe-801f-ce92e132df41", Gs) \
    X(MKSBra, "MKS Brass [GS]", "4669aab9-d869-49bd-a3ee-33076d4b8a0c", Gs) \
    X(JuBrGs, "Jump Brass [GS]", "8fb73971-a6df-4c73-a9a7-7748c294cb9b", Gs) \
    X(ProBra, "Pro Brass [GS]", "914ce514-e6b4-4cbb-baa3-712c730a304f", Gs) \
    X(P5Bras, "P5 Brass [GS]", "6a37cfac-260f-4e87-b482-ec71ec6358d0", Gs) \
    X(OrSyBr, "Orchestra Synth Brass [GS]", "4c74dc07-a2fa-41e5-86b8-4b868131d674", Gs) \
    X(OcSyBr, "Octave Synth Brass [GS]", "7397fc18-d973-43ea-baba-9ce696259eba", Gs) \
    X(HybBra, "Hybrid Brass [GS]", "b80b7d04-d2ea-4069-8d77-b424dbc8dabd", Gs) \
    X(OcSyB2, "Octave Synth Brass 2 [GS]", "d79a06a0-c928-449c-9747-98470b179433", Gs) \
    X(BPFBra, "BPF Brass [GS]", "3894d497-901a-41b2-9252-9450b582b412", Gs) \
    X(SoBrGs, "Soft Brass [GS]", "5d5920d7-c9dc-4268-8b90-5f4c4ec2cc2f", Gs) \
    X(WarBra, "Warm Brass [GS]", "5f9349e2-f3ca-40b1-9213-90ca1e385935", Gs) \
    X(SyB3Gs, "Synth Brass 3 [GS]", "8bcdd94b-6d4a-4086-8eea-b0507f4bca54", Gs) \
    X(SyBrGs, "Sync Brass [GS]", "b5e9323f-5d4d-4a08-b19e-eb6ed9cf88c7", Gs) \
    X(FaSyBr, "Fat Synth Brass [GS]", "d93ab1b9-29ae-4fb0-bea2-e956d49568b7", Gs) \
    X(DeSyBr, "Deep Synth Brass [GS]", "04f81a62-b3cd-432c-b87e-a3fffb2de0c6", Gs) \
    X(SyBrSf, "Synth Brass sfz [GS]", "0660d113-0a5a-46f1-a380-2eb594c2b7ed", Gs) \
    X(OBBras, "OB Brass [GS]", "3303aaac-083e-405e-b71c-194f12106f85", Gs) \
    X(ResBra, "Resonant Brass [GS]", "28c14876-a0a8-4d0a-9762-a3cf122c373d", Gs) \
    X(DiSqBr, "Distortion Square Brass [GS]", "c38654c9-4409-4edc-a1f4-1fec31969f50", Gs) \
    X(J8000S, "JP8000 Saw Brass [GS]", "3b148781-8b6a-4085-b8ba-ebae095455df", Gs) \
    X(VelBr1, "Velo Brass 1 [GS]", "5b635e5b-6537-451e-929b-bc1cf058c75c", Gs) \
    X(Transb, "Transbrass [GS]", "30ebe253-3d9e-41f2-bc5e-c7da78d55115", Gs) \
    X(SoSaEx, "Soprano Sax Expressive [GS]", "2e7c97e5-2b66-40e7-847c-736f68760c14", Gs) \
    X(AlSaEx, "Alto Sax Expressive [GS]", "bdc249a4-b8b0-419a-93d2-760f482959c3", Gs) \
    X(GroSax, "Grow Sax [GS]", "5662c1d6-8f82-45c9-aa39-276bdff6db71", Gs) \
    X(AlSaTr, "Alto Sax + Trumpet [GS]", "dd0221c5-9d50-4354-8b42-3f07271eb93a", Gs) \
    X(SaSeGs, "Sax Section [GS]", "002ac10b-d1a6-4320-a9f5-9ebedc71aa9e", Gs) \
    X(TeSaGs, "Tenor Sax: [GS]", "ee06123a-7733-4010-894e-db67706972f4", Gs) \
    X(BrTSGs, "Breathy Tenor Sax: [GS]", "85728442-a910-4d71-b5f1-c88d1d32c1d9", Gs) \
    X(SyTeSa, "Synth Tenor Sax [GS]", "cd5f18d5-fbdc-4682-a1e2-27e177f4cbb8", Gs) \
    X(BaSaGs, "Baritone Sax: [GS]", "b9cb5deb-fbb3-41f5-bf5e-7e5e109df1dc", Gs) \
    X(BaTeSa, "Baritone & Tenor Sax [GS]", "b97b8836-e55c-4429-afaf-85ad16b35a89", Gs) \
    X(ObExGs, "Oboe Expressive [GS]", "2f2e7425-7029-4d10-98ce-6d435170755d", Gs) \
    X(MulRee, "Multi Reed [GS]", "68c676d1-e80e-4dec-b214-fb6a18d1c66c", Gs) \
    X(BsClar, "Bs Clarinet [GS]", "2d68b58b-50aa-4d33-9487-e335fa323892", Gs) \
    X(MulWin, "Multi Wind [GS]", "fa08c6d7-a978-416f-91c9-505d18f5d178", Gs) \
    X(QuaWin, "Quad Wind [GS]", "f87240a6-58b3-44b4-a6a1-364701875ce0", Gs) \
    X(PiccGs, "Piccolo: [GS]", "56070713-3f0c-4b83-a22d-84a0226c4e18", Gs) \
    X(Nay, "Nay [GS]", "c82d6fa0-c8b3-4807-a93c-b143ef0d0f74", Gs) \
    X(NayTre, "Nay Tremolo [GS]", "143c00e2-5be2-452e-b30b-c84da886fe60", Gs) \
    X(Di, "Di [GS]", "f7bbf981-b590-40f7-91b9-2c62d74ef249", Gs) \
    X(Flute2, "Flute 2: [GS]", "23dee93f-da31-4410-88fd-a2fc486c9ccb", Gs) \
    X(FluExp, "Flute Expressive [GS]", "d6cad630-8788-4fc8-9592-406dd780745a", Gs) \
    X(FluTra, "Flute Travelso [GS]", "a7409c38-0fab-421e-92d0-a58821606247", Gs) \
    X(FluVio, "Flute + Violin [GS]", "63f42a9d-6304-41a7-a295-b0af56a2207e", Gs) \
    X(PipRee, "Pipe & Reed [GS]", "685d5b41-ff93-4c8f-b304-db3c08f6ca24", Gs) \
    X(TroFlu, "Tron Flute [GS]", "079b5f14-8ccf-4d7c-b1b0-f4161f980b4a", Gs) \
    X(IndFlu, "Indian Flute [GS]", "d059c24f-414c-48c6-adc9-e7d6cd8804d6", Gs) \
    X(KawaGs, "Kawala [GS]", "5c2baf9b-726a-4171-aa21-6817a562f04c", Gs) \
    X(Zampon, "Zampona [GS]", "de5c5cb8-975b-49b2-9739-87c07c94a666", Gs) \
    X(ZamAtt, "Zampona Attack [GS]", "7122a8f9-bb06-4bae-a65c-a66ddba38a12", Gs) \
    X(TinWhi, "Tin Whistle [GS]", "ee7aeb7a-0950-42df-8e8f-675ebe3a05c1", Gs) \
    X(TiWhNm, "Tin Whtstle Nm [GS]", "fe5e04fd-11bc-4ee8-8bc0-9089c16125e4", Gs) \
    X(TiWhOr, "Tin Whtstle Or [GS]", "973eb94b-d4ce-4d7c-9689-b0f7fbfb81ef", Gs) \
    X(ShakGs, "Shakuhachi: [GS]", "0821c8a3-40c1-4004-b748-ebda5cd8579d", Gs) \
    X(Whist2, "Whistle 2 [GS]", "1c53a256-47fe-4bb2-aff5-3be39a02abd6", Gs) \
    X(MGSqua, "MG Square [GS]", "19a71bbe-52a1-40d8-b8f3-407345a04279", Gs) \
    X(HolMin, "Hollow Mini [GS]", "d42bc677-40b0-4046-ba42-d448bce1c26c", Gs) \
    X(MellFM, "Mellow FM [GS]", "6b5df502-2792-4b8a-9bbe-5a7fa662b8ac", Gs) \
    X(CCSolo, "CC Solo [GS]", "08e01766-8fb1-4b16-a8e9-16844eecc823", Gs) \
    X(Shmoog, "Shmoog [GS]", "1359e82a-39f1-4b20-b880-a7567176cd69", Gs) \
    X(LMSqGs, "LM Square [GS]", "dae7d043-7a45-4929-bfe4-7b6ded63065e", Gs) \
    X(J8000T, "JP8000 TWM [GS]", "6f5e923d-0fd8-43ba-9d44-f273cd0cf81d", Gs) \
    X(Si2600, "2600 Sine [GS]", "2154a01f-e178-48bd-bd71-96b7e51ee127", Gs) \
    X(SiLeGs, "Sine Lead [GS]", "b7ed1ceb-79df-496a-bcdc-f3e8ffee32d5", Gs) \
    X(KGLead, "KG Lead [GS]", "3bea94f5-0553-4e98-a8a9-3de1ec0e079e", Gs) \
    X(TwiSin, "Twin Sine [GS]", "8c8a0450-92f8-46ca-88cc-4c65c9799960", Gs) \
    X(P5Squa, "P5 Square [GS]", "87464302-e316-4c81-afd7-c22cff3abecb", Gs) \
    X(OBSqua, "OB Square [GS]", "ff31dd48-c547-4dc2-b10c-e4e48b1c68ea", Gs) \
    X(JP8Squ, "JP-8 Square [GS]", "3626d8d1-6681-4090-bdbc-d266036bdbec", Gs) \
    X(DisSqu, "Distortion Square [GS]", "236c0fed-7b58-45d5-ba15-2b469393b959", Gs) \
    X(SD3031, "303 Square Distortion 1 [GS]", "f032fcaa-23a2-4775-8faf-a7057855bdf6", Gs) \
    X(Di3032, "303 Square Distortion 2 [GS]", "e99a078f-97da-4f53-a24e-f928ba2df2de", Gs) \
    X(MiS303, "303 Mix Square [GS]", "83d0fcec-0f0f-449c-a414-c525da77e3d2", Gs) \
    X(DuSqSa, "Dual Square & Saw [GS]", "ae0c566d-c386-4aa9-9b35-4f4bf8c8c7d3", Gs) \
    X(PuLeGs, "Pulse Lead [GS]", "e3ae1875-8889-41f8-9942-e2fb13ff49f7", Gs) \
    X(JP8PL1, "JP8 Pulse Lead 1 [GS]", "022a7eae-aa6f-4737-90d1-03b8f6687807", Gs) \
    X(JP8PL2, "JP8 Pulse Lead 2 [GS]", "913d3247-863e-4bd5-add0-6c54f5a8c6e7", Gs) \
    X(MGRePu, "MG Resonant Pulse [GS]", "1f590ab1-2eea-4a89-9b56-8cd01259f9eb", Gs) \
    X(JP8PL3, "JP8 Pulse Lead 3 [GS]", "caa70083-10d7-4bcd-be67-ff9b2dd30fef", Gs) \
    X(RiL260, "260 Ring Lead [GS]", "04cd1a43-66e1-4afe-b6fc-3254b22b2563", Gs) \
    X(DiL303, "303 Distortion Lead [GS]", "37c3228c-8cfc-4d7d-98c3-3158e267c889", Gs) \
    X(J8000D, "JP8000 Distortion Lead [GS]", "ff52d377-0907-4606-8aa8-81791d73443c", Gs) \
    X(HiSiLe, "HipHop Sin Lead [GS]", "1d8860af-390a-4bb1-b1f1-aa7b9353605e", Gs) \
    X(HiSqLe, "HipHop Square Lead [GS]", "7eced399-1f0c-4f70-8007-62bae90dd9e9", Gs) \
    X(HiPuLe, "HipHop Pulse Lead [GS]", "950c5bb0-eb6b-421d-b030-c98dd9d2d3de", Gs) \
    X(FluPul, "Flux Pulse [GS]", "6fdd9619-6aef-4b6d-82aa-0b0175bbf7ae", Gs) \
    X(OB2Saw, "OB2 Saw [GS]", "96fd07bb-3030-41ef-a5ad-ec787e7cd402", Gs) \
    X(PulSaw, "Pulse Saw [GS]", "a0625781-9b99-4086-a9d8-c57795d319d5", Gs) \
    X(FeliGR, "Feline GR [GS]", "d17a6cd1-1f75-4cf7-a94e-65bacc5f9c1c", Gs) \
    X(BiLeGs, "Big Lead [GS]", "ba65356f-ac8b-4450-ba29-b239c6202ec6", Gs) \
    X(VelLea, "Velo Lead [GS]", "d23abac2-31ec-44a0-ad7e-d4ccc35b2210", Gs) \
    X(GR300, "GR-300 [GS]", "1e312120-c6b6-4cfe-ab16-495c030b064c", Gs) \
    X(LASaw, "LA Saw [GS]", "b25aaee1-80ed-4ad0-8dfc-a78bf0093894", Gs) \
    X(DocSol, "Doctor Solo [GS]", "218ccf23-bfc1-494f-9be7-203edd5dc3c6", Gs) \
    X(FaSLGs, "Fat Saw Lead [GS]", "fab38dc3-7327-4455-91ff-1dff33265c5a", Gs) \
    X(JP8000, "JP8000 Saw [GS]", "804b8bcc-45da-47a6-9cbd-05702116c8b8", Gs) \
    X(D50FaS, "D-50 Fat Saw [GS]", "66f28ab6-9658-4bf8-85b5-e46c856c1bf5", Gs) \
    X(OBDoSa, "OB Double Saw [GS]", "65d43805-8ad8-47f7-996e-02f8b398745c", Gs) \
    X(JPDoSa, "JP Double Saw [GS]", "8bf1b0bb-2921-4a10-b972-ef3357316201", Gs) \
    X(FaSaL2, "Fat Saw Lead 2 [GS]", "1e131ef3-74a3-4c78-b1c9-b5222f37de41", Gs) \
    X(JPSuSa, "JP Super Saw [GS]", "016802b1-491e-44df-9184-3f1ca63a6683", Gs) \
    X(WaSyGs, "Waspy Synth [GS]", "ba9916ca-0ab2-4cec-a2e1-62cc498f2500", Gs) \
    X(PMLead, "PM Lead [GS]", "27af7867-8740-463b-883a-0e03de487faa", Gs) \
    X(CSSaLe, "CS Saw Lead [GS]", "675fe21f-105f-4f6f-8689-85aa226c56d4", Gs) \
    X(MGSaw1, "MG Saw 1 [GS]", "ba38a46a-a3b5-4449-a0bb-67020a550f92", Gs) \
    X(MGSaw2, "MG Saw 2 [GS]", "744cf21e-942b-4269-9191-d99642f3754c", Gs) \
    X(OBSaw1, "OB Saw 1 [GS]", "99cf57ab-1a18-417f-b59f-582b2368e068", Gs) \
    X(OBSaw2, "OB Saw 2 [GS]", "489c797c-46a7-422e-9327-2fe475b039ed", Gs) \
    X(D50Saw, "D-50 Saw [GS]", "fb311370-bbdd-4a24-82c3-9fcbb3f47c95", Gs) \
    X(SH101S, "SH-101 Saw [GS]", "16776c2f-d4ef-4450-b9e8-83724169d3bd", Gs) \
    X(CSSaw, "CS Saw [GS]", "e953f78b-eb9a-40d1-9ce3-9e82acb5b6d2", Gs) \
    X(MGSaLe, "MG Saw Lead [GS]", "074173c8-f98a-4a03-8abc-b8b68c58bd6f", Gs) \
    X(OBSaLe, "OB Saw Lead [GS]", "5381dc2a-3dbc-4bb0-b412-d4e47744125d", Gs) \
    X(P5SaLe, "P5 Saw Lead [GS]", "42508515-2183-40c9-bb5f-973f85627d3b", Gs) \
    X(MGUnis, "MG unison [GS]", "35fda808-4f5a-4f8a-a9fd-5ff80a717785", Gs) \
    X(OcSLGs, "Octave Saw Lead [GS]", "36a03548-6bd8-49a3-94aa-f59be52ba065", Gs) \
    X(NatLea, "Natural Lead [GS]", "9d54e2a6-9aa4-4bd5-b55d-f842b8fb6915", Gs) \
    X(SeqSa1, "Sequence Saw 1 [GS]", "81e46285-7846-4d3a-98b2-3d9c30b134e5", Gs) \
    X(SeqSa2, "Sequence Saw 2 [GS]", "77216046-a232-4434-ad2f-83f822823ab8", Gs) \
    X(ResSaw, "Resonant Saw [GS]", "69b0ae75-354e-4fb4-add5-5327ea344f4c", Gs) \
    X(CheSa1, "Cheese Saw 1 [GS]", "ee9cd85c-4ea1-420d-9e46-b35e4e1f5b30", Gs) \
    X(CheSa2, "Cheese Saw 2 [GS]", "cf20fa82-6c44-4c73-88fd-79961a621144", Gs) \
    X(RhySaw, "Rhythmic Saw [GS]", "ec85451c-d5fb-4e87-b3e6-bf8a4b133924", Gs) \
    X(SeqSaw, "Sequenced Saw [GS]", "eab0d467-f163-4a3a-81a8-1740dc9be9b5", Gs) \
    X(TecSaw, "Techno Saw [GS]", "32622423-3659-4eeb-8165-5bfd16e43d42", Gs) \
    X(VeSyGs, "Vent Synth [GS]", "24092ac4-3cea-4e76-a4ef-fcb1d0c635c9", Gs) \
    X(PuPaLe, "Pure Pan Lead [GS]", "42d1d202-660d-4dda-8f00-d314153dc79d", Gs) \
    X(LMPuLe, "LM Pure Lead [GS]", "b060ffdb-16f8-492c-afc9-6a6c9842eb76", Gs) \
    X(LMBlLe, "LM Blow Lead [GS]", "932f2b1e-1059-4b18-8dab-29ff3acd882d", Gs) \
    X(TBLead, "TB Lead [GS]", "4ec4f774-812b-401c-8a70-fbedaa8db061", Gs) \
    X(HybLea, "Hybrid Lead [GS]", "bcb91695-c3fa-47d1-bd83-fd102904809e", Gs) \
    X(UnSqLe, "Unison Square Lead [GS]", "5c4568b5-a83e-4725-8e2f-be1686fac329", Gs) \
    X(FaSoLe, "Fat Solo Lead [GS]", "9330d6fe-f305-4788-8cb0-626b4d8ee0f8", Gs) \
    X(ForLea, "Forceful Lead [GS]", "bdb41f6b-4eba-45b3-8813-82b8de0e52b7", Gs) \
    X(OcUnLe, "Octave Unison Lead [GS]", "2cbd0697-f901-43b0-a645-ff76901f7716", Gs) \
    X(UnSaLe, "Unison Saw Lead [GS]", "6c64aa5a-2129-4628-981c-820063ad5379", Gs) \
    X(MadLea, "Mad Lead [GS]", "5be37cdd-d57b-4fe6-85df-f9f24721170d", Gs) \
    X(CroLea, "Crowding Lead [GS]", "07b9d12e-3ef0-4684-8f16-a4782c2b6a01", Gs) \
    X(DouSqu, "Double Square [GS]", "355ddc8c-72f1-4001-bd8f-a0f82b91c794", Gs) \
    X(WiLeGs, "Wire Lead [GS]", "48f90b6d-1861-416a-8294-f2f9f9a6590f", Gs) \
    X(FBChar, "FB. Charang [GS]", "7bf0f8ab-a2b9-49db-85ee-dae5621dcc32", Gs) \
    X(FaGRLe, "Fat GR Lead [GS]", "d1f51cc2-0bd0-4e72-98d3-e7230acb81da", Gs) \
    X(WiGRLe, "Windy GR Lead [GS]", "e6c4d589-18b5-4ac9-9f3f-5cba28d9fd04", Gs) \
    X(MeGRLe, "Mellow GR Lead [GS]", "c925cb1d-c66f-4a21-8ce9-447f28df3f83", Gs) \
    X(GRPuls, "GR & Pulse [GS]", "84b151f2-7cce-4c98-b344-ffc3f46a8b81", Gs) \
    X(DisLea, "Distortion Lead [GS]", "c109d1d5-b3eb-42c2-b37d-4d8b1f7ffb21", Gs) \
    X(AciGu1, "Acid Guitar 1 [GS]", "0f27211d-8439-4740-9712-4cb16ec2d964", Gs) \
    X(AciGu2, "Acid Guitar 2 [GS]", "9e92d6b7-6f36-46d7-9ef7-a0a51866feee", Gs) \
    X(DaDiGu, "Dance Distortion Guitar [GS]", "caf4f1cc-e49a-443f-b093-0d5969563644", Gs) \
    X(DaDiG2, "Dance Distortion Guitar 2 [GS]", "6910cf80-a96f-45db-aaaa-fd0047911e24", Gs) \
    X(P5SyLe, "P5 Sync Lead [GS]", "cb126bfb-b34b-4246-b000-9c3ddaa17ee3", Gs) \
    X(FatSyn, "Fat SyncLead [GS]", "e9182de5-6bbf-42e3-8559-f894c2b3af38", Gs) \
    X(RocLea, "Rock Lead [GS]", "c24dd716-ebce-480e-9c6e-a0b4b871df4c", Gs) \
    X(DeSy5t, "5th Deca Sync [GS]", "03222d7b-00fd-4a39-9ee7-7d00bc4df39c", Gs) \
    X(DirSyn, "Dirty Sync [GS]", "95c68a4a-1496-4146-a1e5-f0eacbd9386b", Gs) \
    X(DuSyLe, "Dual Sync Lead [GS]", "ae653c78-238b-418b-9f22-db424f9264bc", Gs) \
    X(LABrLd, "LA Brass Ld [GS]", "00b73862-4531-4dfb-bc1f-12f5e969cf71", Gs) \
    X(JuSuOs, "JUNO Sub Oscillator [GS]", "97125fd0-b570-4d38-b603-aae297d6b8a0", Gs) \
    X(SO2600, "2600 Sub Oscillator [GS]", "37c2e336-37dc-4b29-b2dd-7f0ccd0421db", Gs) \
    X(J8000F, "JP8000 Fd Oscillator [GS]", "dae721de-c766-4ac9-b8d3-8f1c754c438f", Gs) \
    X(SolVo2, "Solo Vox 2 [GS]", "d7b14dc5-8f7e-4198-8850-7fc345cbec8d", Gs) \
    X(VoLeGs, "Vox Lead [GS]", "5f224331-5d6c-4d39-b7f9-5203988d3d8d", Gs) \
    X(LFOVox, "LFO Vox [GS]", "16991e79-4040-4c02-ac62-a7eee84eeaf8", Gs) \
    X(VoxLe2, "Vox Lead 2 [GS]", "ac9004eb-8bcd-4d33-b5bc-22ae10e8fcc9", Gs) \
    X(BigFiv, "Big Fives [GS]", "ff91eaec-4e80-475f-9e34-0a2178999194", Gs) \
    X(Lea5th, "5th Lead [GS]", "518588ed-e486-4cdb-8cc1-3fea51ee5288", Gs) \
    X(AnCl5t, "5th Ana.Clav [GS]", "ec6b077a-cce9-4966-8215-1132e13dbe10", Gs) \
    X(Pul5th, "5th Pulse [GS]", "9b538910-8dc7-4da9-8ff8-f381d61bc271", Gs) \
    X(JP5tSa, "JP 5th Saw [GS]", "2f4c15c6-fcf7-425d-848d-cee4abb9ea08", Gs) \
    X(J80005, "JP8000 5th FB [GS]", "a4c94ab8-14b4-43e0-940e-7d765a4017ab", Gs) \
    X(Lea4th, "4th Lead [GS]", "3ff63b64-3c6c-4d9a-b3ae-0a8c04338402", Gs) \
    X(BigRaw, "Big & Raw [GS]", "3a2a4176-a8ac-442a-9d8e-2eb64cab09f0", Gs) \
    X(FaPeGs, "Fat & Perky [GS]", "1d510b66-ed8f-4d25-bcae-c02cafef2675", Gs) \
    X(JunRav, "JUNO Rave [GS]", "8e6f9910-b392-4f4b-8965-4a4b1bb5f20b", Gs) \
    X(JP8BL1, "JP8 Bass Lead 1 [GS]", "11020ec7-ec61-4e41-ad6c-955711f30f3b", Gs) \
    X(JP8BL2, "JP8 Bass Lead 2 [GS]", "4265dfce-bd93-4576-bbf3-b7effa034550", Gs) \
    X(SH5BaL, "SH-5 Bass Lead [GS]", "56628847-61fc-408e-a707-48a2c8c7a949", Gs) \
    X(DelLea, "Delayed Lead [GS]", "92b18cce-1fe9-4e75-9fee-1b5a389af17a", Gs) \
    X(Fanta2, "Fantasia 2 [GS]", "eafa4f9b-6016-4e20-beea-f80c122597b3", Gs) \
    X(NeAgPa, "New Age Pad [GS]", "f35dc97b-2638-46c4-9377-0ac94567d489", Gs) \
    X(BelHea, "Bell Heaven [GS]", "6a3afa8a-55d6-4c93-b534-e1a429e0bf37", Gs) \
    X(Fanta3, "Fantasia 3 [GS]", "292dc812-e058-497e-9607-9b4a083076e0", Gs) \
    X(Fanta4, "Fantasia 4 [GS]", "54734e27-2008-4b87-ad1b-51c60b9aa73d", Gs) \
    X(AfterD, "After D ! [GS]", "6637e8b8-8fdb-43dc-a220-26235f199f57", Gs) \
    X(HaP260, "260 Harm Pad [GS]", "369b22f2-4a3a-473e-b231-6fb94c2ada6b", Gs) \
    X(ThiMat, "Thick Matrix [GS]", "12ec2d91-b0b1-4ccd-94c8-1573975a83b3", Gs) \
    X(HoPaGs, "Horn Pad [GS]", "66e8526f-d0bd-4634-9ee5-8b7452ce87c5", Gs) \
    X(RotStr, "Rotary Strng [GS]", "43eb67bc-985c-42de-ace2-84426dbe26ee", Gs) \
    X(OBSoPa, "OB Soft Pad [GS]", "d7dbd188-bea9-4a07-b835-a37c67b39c26", Gs) \
    X(SiPaGs, "Sine Pad [GS]", "bb1864db-de39-4884-a51a-1a3b44f348be", Gs) \
    X(OBSoP2, "OB Soft Pad2 [GS]", "11a6c4fe-66c7-4ad3-aeb4-54b72381717c", Gs) \
    X(OctPad, "Octave Pad [GS]", "e33dba9f-4c43-4827-b9ee-0747bd79497f", Gs) \
    X(StaPad, "Stack Pad [GS]", "ccb332e9-06ea-4080-afbd-460b26a5c5af", Gs) \
    X(HumPad, "Human Pad [GS]", "792d243d-b074-4682-beb6-55381f959c95", Gs) \
    X(SyBrPa, "Sync Brs. Pad [GS]", "2dc41fdc-2f10-47c8-98e1-fbb0526584cd", Gs) \
    X(OcPWPa, "Octave PWM Pad [GS]", "16c1c16c-4dc0-4788-8398-3a7d8ffbca68", Gs) \
    X(JPSoPa, "JP Soft Pad [GS]", "df55b556-79fe-47db-96b4-3f2c5f66cd1e", Gs) \
    X(Pol80s, "80's Polysynth [GS]", "83815f63-60ab-4b7c-9b48-2b03a38964f1", Gs) \
    X(Polys2, "Polysynth 2 [GS]", "806c1ad2-0b12-47e7-b021-cda9b1a216fc", Gs) \
    X(PolKin, "Polysynth King [GS]", "ab94ab9f-212d-4f4c-bd09-0e205a3cf09d", Gs) \
    X(SupPol, "Super Polysynth [GS]", "5afb6693-d5e6-47ee-9ba0-9b62c86869fc", Gs) \
    X(PowSta, "Power Stack [GS]", "e4842a35-742c-42e2-bc49-10578d602ca4", Gs) \
    X(OctSta, "Octave Stack [GS]", "28fdd1b9-8c15-4864-bb8f-bc32c938e23c", Gs) \
    X(ResSta, "Resonant Stack [GS]", "864efb9f-e83f-4e2a-bb64-4933bd2faaec", Gs) \
    X(TecSta, "Techno Stack [GS]", "1b79ccff-086f-49e9-ada5-84878d912b54", Gs) \
    X(PulSta, "Pulse Stack [GS]", "0cb2f293-a4ce-4a12-beca-d186690f693f", Gs) \
    X(TwOcRa, "Twin Octave Rave [GS]", "0afdc118-a42a-4758-8f1f-a8fafb758bff", Gs) \
    X(OctRav, "Octave Rave [GS]", "292e55fc-6146-4a3c-a0f7-145a79a2f951", Gs) \
    X(HapSyn, "Happy Synth [GS]", "1f91250c-1c2c-44d2-be8c-83320ad652ef", Gs) \
    X(ForSwe, "Forward Sweep [GS]", "456d85e8-69ba-4f50-bd83-a241fc941649", Gs) \
    X(RevSwe, "Reverse Sweep [GS]", "9ce6d449-38f6-4690-97b2-1180af54147f", Gs) \
    X(MinRav, "Minor Rave [GS]", "a522b142-bdd5-4218-a2e5-2482b774d7be", Gs) \
    X(HeavII, "Heaven II [GS]", "03762e69-31cd-477d-8704-671f3948d561", Gs) \
    X(SCHeav, "SC Heaven [GS]", "a633be14-219c-47c1-9fc1-2f0ef6310e6c", Gs) \
    X(ItopGs, "Itopia [GS]", "c44d5b1a-ab4f-4dc4-944f-9ed70727ac54", Gs) \
    X(WatSpa, "Water Space [GS]", "0498bd00-273c-40be-beca-b54261094ce2", Gs) \
    X(ColSpa, "Cold Space [GS]", "05007287-dbae-4c71-8621-3e903df3a780", Gs) \
    X(NoiPea, "Noise Peaker [GS]", "62d6bd68-7c94-4de2-bf6c-216df0de494e", Gs) \
    X(BambHi, "Bamboo Hit [GS]", "8bdf8046-d499-42f8-8aa3-0bbdb777c1b8", Gs) \
    X(CosVoi, "Cosmic Voice [GS]", "a55966f6-7523-43bf-9e2e-956284743c6d", Gs) \
    X(AuhVox, "Auh Vox [GS]", "9cfb29e0-65b6-4a98-9f3a-75f6a945be4f", Gs) \
    X(Auhauh, "AuhAuh [GS]", "fea8ffcd-52c2-4a2b-8441-eb9303cfcfb6", Gs) \
    X(Vocord, "Vocorderman [GS]", "66c2bbbe-e502-4233-96a4-e6c4cc7603f4", Gs) \
    X(SoBePa, "Soft Bell Pad [GS]", "9ee66bd1-003c-4ab2-acf6-45901e343b5e", Gs) \
    X(JP8SqP, "JP8 Square Pad [GS]", "149784e1-3a9e-4c86-8d38-abcbe256293b", Gs) \
    X(BePa7t, "7th Bell Pad [GS]", "ad4b1b66-0a6a-48d9-a91b-539688f28953", Gs) \
    X(SteGla, "Steel Glass [GS]", "4d2b82b8-f4d5-4d12-9034-e104f2216b6d", Gs) \
    X(BotSta, "Bottle Stack [GS]", "fbc54c1e-11a7-4b5e-87d2-ba40bd42ebe9", Gs) \
    X(TiPaGs, "Tine Pad [GS]", "8fe45fd4-ac37-4481-bb48-e61418b2f468", Gs) \
    X(PanPad, "Panner Pad [GS]", "39bda6d2-b36f-4275-a62c-e6ccc8ffd6c6", Gs) \
    X(StePad, "Steel Pad [GS]", "f9773053-ca9b-42a3-b093-3aced2d13116", Gs) \
    X(SpeRav, "Special Rave [GS]", "3cdb3fcc-d492-477c-b1c8-9e087a63f9b0", Gs) \
    X(MetPa2, "Metal Pad 2 [GS]", "39824fec-f2ad-4e62-a08c-230a9cbc5871", Gs) \
    X(VoxPad, "Vox Pad [GS]", "338085f9-0638-4717-9d9f-4fd3a87ed76a", Gs) \
    X(VoxSwe, "Vox Sweep [GS]", "84a428dd-6e88-47fd-a5ee-fa9e43652955", Gs) \
    X(HorPad, "Horror Pad [GS]", "95973f93-9dfc-46b5-aaa7-1b2f0591bec9", Gs) \
    X(SynPad, "SynVox Pad [GS]", "5502c624-46e3-4a39-8985-ae04cd9d5f01", Gs) \
    X(SynPa2, "SynVox Pad 2 [GS]", "e5aa3726-0a65-466f-b527-a254ca83edb9", Gs) \
    X(BreRis, "Breath & Rise [GS]", "4245fb83-31f2-45a0-97bb-c5111fce2791", Gs) \
    X(TeaVoi, "Tears Voices [GS]", "f1d46753-b69e-4da2-b6de-ad4a43c344d6", Gs) \
    X(PoPaGs, "Polar Pad [GS]", "58addd0f-756f-4637-8dc1-7dab398f4d1f", Gs) \
    X(AmbBPF, "Ambient BPF [GS]", "a0d94ea9-e414-4314-8ce5-c0cd6756489d", Gs) \
    X(SyncPa, "Sync Pad [GS]", "43975851-4b52-4f59-a419-581786c40b57", Gs) \
    X(Warrio, "Warriors [GS]", "1b06999f-02f6-424a-883a-f1ad3c52a14b", Gs) \
    X(ConvGs, "Converge [GS]", "9d52e737-64b1-45b1-9b58-65879d928555", Gs) \
    X(ShwiGs, "Shwimmer [GS]", "c3484d5f-293f-4bea-8ec7-ffb31787227d", Gs) \
    X(CelPad, "Celestial Pad [GS]", "8e9cabe5-b35a-4ab3-bf2b-36a95b63d9b6", Gs) \
    X(BagSwe, "Bag Sweep [GS]", "131d6a18-3d6a-4d24-841f-900ddee472c4", Gs) \
    X(SwePip, "Sweep Pipe [GS]", "f71c2fa1-e150-41e2-a35c-d17c99e26e17", Gs) \
    X(SweSta, "Sweep Stack [GS]", "be79a3d3-c9f0-4793-a48f-e13f9205aa29", Gs) \
    X(DeeSwe, "Deep Sweep [GS]", "d52f6afa-5410-4e87-97c5-0131d12d73ea", Gs) \
    X(StrPad, "Stray Pad [GS]", "64830695-5dd9-48eb-841c-2a30821df1dc", Gs) \
    X(HaRaGs, "Harmo Rain [GS]", "dc88b2f9-7352-4921-9dbe-24056d488a78", Gs) \
    X(AfrWoo, "African wood [GS]", "6786076c-b6fc-4df8-bccc-bb2a49ce461c", Gs) \
    X(AnkPad, "Anklung Pad [GS]", "6582902b-11c0-453c-821b-c54659b7516f", Gs) \
    X(RatPad, "Rattle Pad [GS]", "a370b899-37a4-43e6-acea-e455c1555579", Gs) \
    X(SawImp, "Saw Impulse [GS]", "6e56d76b-2d97-4a2a-8240-5757fbabad49", Gs) \
    X(StraSt, "Strange Str. [GS]", "0e57b25a-a1c8-4c9e-ac63-85790a4bf7c6", Gs) \
    X(FasPad, "FastFWD Pad [GS]", "e26753d7-8551-4cc4-a736-a2c9b2845b7f", Gs) \
    X(ClPaGs, "Clavi Pad [GS]", "79130f00-912c-485b-bdff-07ec259d5b57", Gs) \
    X(EPPad, "EP Pad [GS]", "fd6d8e25-b8ed-499f-934d-56bc0a5ce9b7", Gs) \
    X(TamPad, "Tambra Pad [GS]", "3580b802-4d8f-402f-a495-c4654b9b4bce", Gs) \
    X(CPPad, "CP Pad [GS]", "8d905a1d-aea5-4e76-8ed1-337e9745f3da", Gs) \
    X(AnceGs, "Ancestral [GS]", "819bd2b7-0ded-48a5-bef9-e85c02b49d13", Gs) \
    X(ProlGs, "Prologue [GS]", "abf43ef7-f958-4027-befa-e98c9f5663b0", Gs) \
    X(Prolo2, "Prologue 2 [GS]", "c789e55c-f20c-424a-ab81-b03f0f1e593e", Gs) \
    X(HolStr, "Hols Strings [GS]", "bc1de0c4-7b0e-4168-9f04-f91ce296185d", Gs) \
    X(HisWav, "History Wave [GS]", "143c063a-0d64-4d0e-8c28-cafdce4933ee", Gs) \
    X(RaveGs, "Rave [GS]", "ad470453-c0fe-4281-b3e6-972f041933d5", Gs) \
    X(SyMaGs, "Synth Mallet [GS]", "a8e2c5c8-dc68-4b25-8dca-bf286de7d5f0", Gs) \
    X(SoCrGs, "Soft Crystal [GS]", "23ec5ce2-7cb3-42fa-91b7-ba8226555de8", Gs) \
    X(RouGlo, "Round Glock [GS]", "cbb94e3f-0432-4719-9ae6-824751154ca0", Gs) \
    X(LouGlo, "Loud Glock [GS]", "9e58a0ec-9e55-4e7e-bd53-5de33af3ff3b", Gs) \
    X(GloChi, "Glocken Chime [GS]", "03acecc6-de5b-4c13-ae70-db99dfe748e1", Gs) \
    X(ClBeGs, "Clear Bells [GS]", "52e31f02-4abe-4e06-84f0-be56aebba99c", Gs) \
    X(ChrBGs, "Christmas Bells [GS]", "c489bf6b-9b67-483d-b3cd-1753843df19a", Gs) \
    X(VibBel, "Vibra Bells [GS]", "99963f20-5063-49d5-b5cc-738c8c43e6a5", Gs) \
    X(DigBel, "Digi Bells [GS]", "4966a7b5-37b9-4a17-8ac1-4571d69691e9", Gs) \
    X(MusBel, "Music Bells [GS]", "49303b99-986d-4af2-abad-114cf7ce90e8", Gs) \
    X(AnaBel, "Analog Bells [GS]", "7eb03dad-2834-48f4-a155-7171b2e8a342", Gs) \
    X(BloBel, "Blow Bells [GS]", "cf7c604d-d170-41fd-bcc3-a4134ea9deb8", Gs) \
    X(HypBel, "Hyper Bells [GS]", "283dbe67-c844-446d-bd49-9397854bea05", Gs) \
    X(ChoBel, "Choral Bells [GS]", "9c2c9a77-f86c-4fea-861e-8e352adba2f6", Gs) \
    X(AiBeGs, "Air Bells [GS]", "d46af3ee-0a4b-4430-8a44-d068a0e6510e", Gs) \
    X(BeHaGs, "Bell Harp [GS]", "45ade68e-a0c3-4339-9d1a-117627eaabbd", Gs) \
    X(GameGs, "Gamelimba [GS]", "f948a32b-9b28-4fe4-bb7d-87af54bbcae4", Gs) \
    X(JunBel, "JUNO Bells [GS]", "239786d9-ffff-43d8-99e6-74f28719ad52", Gs) \
    X(JPBell, "JP Bells [GS]", "c3f946ea-e4e3-468c-97d3-69f2b54e1065", Gs) \
    X(PizBel, "Pizz Bells [GS]", "8d23c06d-c5a8-4a5f-9032-6316a25731e2", Gs) \
    X(BotBel, "Bottom Bells [GS]", "90ee7a48-bd67-4fc8-b9d0-80a2af2c6567", Gs) \
    X(WaAtGs, "Warm Atmosphere [GS]", "0f98e7df-7ddf-4406-b6ea-7d57f3b9416f", Gs) \
    X(NyHaGs, "Nylon Harp [GS]", "1a58b150-868a-4875-aa09-a0214edbf443", Gs) \
    X(Harpvo, "Harpvox [GS]", "3def0235-ad30-4e3c-a1fd-faa60236ec64", Gs) \
    X(HolRel, "Hollow Releas [GS]", "208a1b26-35c2-4b4d-b5cd-523193429c42", Gs) \
    X(NylRho, "Nylon + Rhodes [GS]", "f20eedc4-f13c-4a00-a584-6deabee5a73c", Gs) \
    X(AmbPad, "Ambient Pad [GS]", "7222a8d6-7027-4bf0-a4cb-e3e6dd795992", Gs) \
    X(Invisi, "Invisible [GS]", "f66a127d-f998-40e7-948a-892cc8d1046e", Gs) \
    X(PulKey, "Pulsey Key [GS]", "c7306c90-2276-4823-a8cf-1f026fdc3735", Gs) \
    X(NoPiGs, "Noise Piano [GS]", "a4223ec3-e71c-43bd-96ce-5dc140c20af9", Gs) \
    X(HeaAtm, "Heaven Atmosphere [GS]", "9cf7728d-b67c-41cd-a8d2-ef2a5d6eaf88", Gs) \
    X(TamAtm, "Tambra Atmosphere [GS]", "3b3b8ba8-e838-4f70-8bd1-ec79c7b7f010", Gs) \
    X(ShStGs, "Shining Star [GS]", "11c87382-9241-44a9-aad7-883c466a16f3", Gs) \
    X(OBStab, "OB Stab [GS]", "1ff3705c-6fad-4c42-954e-70758428e1e3", Gs) \
    X(BraSta, "Brass Star [GS]", "ca5d1d52-fb62-41a1-8d31-567ac80dfbd4", Gs) \
    X(ChoSta, "Choir Stab [GS]", "339090a7-ea38-42f7-8428-0364443ea30a", Gs) \
    X(D50Ret, "D-50 Retour [GS]", "17c2d164-50a8-4a57-9639-0c6356585fae", Gs) \
    X(SouWin, "Southern Wind [GS]", "fb08bff3-8102-4a98-916e-1b7d07387d88", Gs) \
    X(SymBel, "Symbolic Bell [GS]", "449306c1-568d-469e-995e-5b5f782f703c", Gs) \
    X(OrgBel, "Org Bell [GS]", "425555b9-c049-4928-ab7d-d3d2992121de", Gs) \
    X(Goblin, "Goblinson [GS]", "dd298373-2b53-4cc3-878b-e54b4ac07930", Gs) \
    X(ScFi50, "50's Sci-Fi [GS]", "483b5476-0970-4cf0-a7ad-2fb604fe59ed", Gs) \
    X(Abduct, "Abduction [GS]", "6f0469b4-ece8-4876-85b9-0448adbc7f66", Gs) \
    X(Auhbie, "Auhbient [GS]", "799b8186-11bd-44cf-af87-453823efc14d", Gs) \
    X(LFOPad, "LFO Pad [GS]", "d8eb2c27-5271-47e8-934c-566c7789a8fd", Gs) \
    X(RanStr, "Random Str [GS]", "fb4114b9-3ec2-44af-9499-4b816100f285", Gs) \
    X(RanPad, "Random Pad [GS]", "b9c2cb10-a0c3-4905-9fbd-8c37ec0bb976", Gs) \
    X(LoBiPa, "Low Birds Pad [GS]", "79bf5352-70fc-4dfa-8872-62ff331941df", Gs) \
    X(FalDow, "Falling Down [GS]", "7a09bd4b-0891-45b2-8bd1-52d8173c5661", Gs) \
    X(LFORav, "LFO RAVE [GS]", "b9d8e268-3b24-4bcf-acb5-84367c695d0b", Gs) \
    X(LFOHor, "LFO Horror [GS]", "1212ed19-de76-4432-b237-8b38713b6b4c", Gs) \
    X(LFOTec, "LFO Techno [GS]", "5b7ccf45-79e2-4156-ae8f-d3569cf11446", Gs) \
    X(Altern, "Alternative [GS]", "c2706234-ecf3-4791-9839-6d76bc6103fe", Gs) \
    X(UFOFX, "UFO FX [GS]", "c88d4c58-32cf-44e3-8c27-bd9839ff3c14", Gs) \
    X(GarMan, "Gargle Man [GS]", "e990a82c-a81a-47b5-80b6-0b92aa60ac11", Gs) \
    X(SweeFX, "Sweep FX [GS]", "a0ce6e05-a5ee-4b60-bd00-60bcb576aba7", Gs) \
    X(LMHaCo, "LM Has Come [GS]", "4a6c6760-8d89-4825-9a27-4413fcaff7d9", Gs) \
    X(FalIns, "Fallin Insect [GS]", "30ebd71d-1de5-411d-956d-f7df12ec1da0", Gs) \
    X(LFOOct, "LFO OctaveRave [GS]", "6c9f419c-9376-4898-b5c8-55a2f962047c", Gs) \
    X(JusBef, "Just Before [GS]", "74b2fb1d-a0ff-4095-af56-eda9c6a381d1", Gs) \
    X(RNFlCh, "RND Fl. Chord [GS]", "47a6b305-ad0a-4f37-89bc-a53fc3b337d3", Gs) \
    X(RanEnd, "Random Ending [GS]", "ddd4a3a0-2d6c-463d-9c82-92561908e9fc", Gs) \
    X(RanSin, "Random Sine [GS]", "a27d23f7-3f8b-4e0c-87ae-af46d2a99676", Gs) \
    X(EatFil, "Eating Filter [GS]", "46b9f370-eb4f-48f9-8887-8de5bcb4e2d2", Gs) \
    X(NoSaHi, "Noise & Saw Hit [GS]", "b420211e-c149-45b5-bbb3-e1b1fb8f53ae", Gs) \
    X(PouMag, "Pour Magic [GS]", "cbd262cb-3bc2-47b7-8a7d-effeacdd7690", Gs) \
    X(DanDri, "Dancing Drill [GS]", "eeb5fe8d-367f-49a8-bc3a-0e8225a50762", Gs) \
    X(DirSta, "Dirty Stack [GS]", "f9159fae-0353-4f41-a9ef-0eb7f6eb10b4", Gs) \
    X(BigBlu, "Big Blue [GS]", "0726a888-5f3c-4f67-aa8a-bc0574fcb6ee", Gs) \
    X(StatHi, "Static Hit [GS]", "9958109a-41fa-4496-8e24-9dd9afc618ca", Gs) \
    X(AtMoFX, "Atl. Mod. FX [GS]", "47f9ff68-2a6e-4bdb-bdd3-754b0c73254c", Gs) \
    X(AciCop, "Acid Copter [GS]", "fe9371ed-7e68-424f-97c8-f58e7bbc7810", Gs) \
    X(EchBel, "Echo Bell [GS]", "aeed2a94-d03e-48f0-9d62-4e8100680de8", Gs) \
    X(EcPaGs, "Echo Pan [GS]", "5fadb645-45f0-4695-93d2-5a0cf7c395f3", Gs) \
    X(EchPa2, "Echo Pan 2 [GS]", "ebaefb50-8990-4380-8c01-cb661b60ef1e", Gs) \
    X(BigPan, "Big Panner [GS]", "aba4acfb-30a3-4bd9-97a6-0a9d13dbb2cb", Gs) \
    X(ResPan, "Resonant Panner [GS]", "a68f25e7-50ad-4992-956d-58c1de0f5bc7", Gs) \
    X(WatPia, "Water Piano [GS]", "aa395144-8ea4-4ff4-854d-600dabb819c3", Gs) \
    X(EchSyn, "Echo SynBass [GS]", "0af3a8c8-cc47-4f94-a1bc-9a9edbfe5671", Gs) \
    X(PanSeq, "Pan Sequence [GS]", "06b2f464-06de-4d1b-a049-e4605b9cfdb9", Gs) \
    X(Aqua, "Aqua [GS]", "b58b47a0-555d-4e7a-8ca3-b6ca175a557c", Gs) \
    X(PanLea, "Panning Lead [GS]", "94f20111-fd0a-4af7-a052-1c90d1f8bebe", Gs) \
    X(PanBra, "Panning Brass [GS]", "f3d49aad-f220-4efc-ae35-9a1bd47190a7", Gs) \
    X(StaTh2, "Star Theme 2 [GS]", "1871dd69-e0a9-4f6b-81a4-dff919a91f30", Gs) \
    X(StaMin, "Star Mind [GS]", "01576674-c70c-418c-a329-65f116909dc0", Gs) \
    X(StDuGs, "Star Dust [GS]", "2ca6ad2a-0946-4614-ba45-a7ea7572d8d5", Gs) \
    X(RepTra, "Rep. Trance [GS]", "a1e9d916-a85f-4e75-a97f-829a1edb332e", Gs) \
    X(Ethera, "Etherality [GS]", "aadf9e95-6140-4f47-94a7-9fd90b8a6363", Gs) \
    X(MysPad, "Mystic Pad [GS]", "24eeec5f-870c-44e8-b971-5d4440d1e199", Gs) \
    X(DrePad, "Dream Pad [GS]", "5d59cf8e-a588-4d92-aadd-5975c97f629b", Gs) \
    X(SilPad, "Silky Pad [GS]", "6e00b1f9-1cf6-4411-bb09-3297da998be4", Gs) \
    X(DrePa2, "Dream Pad 2 [GS]", "de726f2a-eb5e-49b4-bee8-143d1e80793a", Gs) \
    X(SilPa2, "Silky Pad 2 [GS]", "ba16f54a-8203-4b96-aa76-696b24ec72ba", Gs) \
    X(NewCen, "New Century [GS]", "8e4d8698-e0bd-4250-a2b8-689e33efe54b", Gs) \
    X(Atm7th, "7th Atmosphere [GS]", "a8023a72-33c6-445f-a9b6-4bbf71b11c75", Gs) \
    X(GalWay, "Galaxy Way [GS]", "ea7774de-b627-4ac2-bb4e-c930214280a1", Gs) \
    X(RisOsc, "Rising Oscillator [GS]", "5c73e52a-9102-41e4-80fb-2e26db0229cb", Gs) \
    X(Sit2Gs, "Sitar 2 [GS]", "2fcfdbb5-898d-4fda-abc7-9f2cb991126b", Gs) \
    X(DetSit, "Detune Sitar [GS]", "566a14f7-f242-494b-a2df-7854d69521d8", Gs) \
    X(Sitar3, "Sitar 3 [GS]", "fc8783c5-f131-4db9-8434-5cb5d0cb5f2d", Gs) \
    X(SitDro, "Sitar/Drone [GS]", "581c1397-232f-4ebc-a5ee-516671bb9018", Gs) \
    X(Sitar4, "Sitar 4 [GS]", "2f50bc29-2132-4ff1-991d-81cd581cc4cd", Gs) \
    X(TambGs, "Tambra [GS]", "27f879bb-4d4b-4bb3-b6d9-a207644c9cb8", Gs) \
    X(TamaGs, "Tamboura [GS]", "0a3e7ec2-85b3-4ff0-ae33-3458afb0a6b8", Gs) \
    X(MuBaGs, "Muted Banjo [GS]", "5791680b-347f-45c4-b379-35bef039096d", Gs) \
    X(RabaGs, "Rabab [GS]", "dffb41ea-17ff-4b18-a480-7ddf7c69374b", Gs) \
    X(SanXia, "San Xian [GS]", "adce97a4-a04f-4c3b-a562-c3926b8a1cff", Gs) \
    X(GopiGs, "Gopichant [GS]", "8b786971-20b5-40d8-bb2b-b0cd5522b849", Gs) \
    X(OudGs, "Oud [GS]", "6aab0e55-a4c4-4999-82b1-e7a9ef11bb00", Gs) \
    X(OudStr, "Oud + Strings [GS]", "5cab4cf3-5b91-4df7-b88d-11114f9ec7ae", Gs) \
    X(PiPaGs, "Pi Pa [GS]", "0deedcc8-980d-4efe-a6f7-0122480b8d08", Gs) \
    X(TsugGs, "Tsugaru [GS]", "6472dd42-abfb-44a3-b5de-3e169038bca2", Gs) \
    X(SynSha, "Synth Shamisen [GS]", "ac409503-55ba-4965-b625-47e61bc6f899", Gs) \
    X(GuZhen, "Gu Zheng [GS]", "9d9ae1c2-698b-4a28-96bf-249e80a1b902", Gs) \
    X(TaKoGs, "Taisho Koto [GS]", "1861dbf7-332b-435d-adb0-f46cf79b43f9", Gs) \
    X(KanoGs, "Kanoon [GS]", "c64e0203-c4f6-4518-aa8d-847cd9d028e9", Gs) \
    X(KanCho, "Kanoon + Choir [GS]", "e85f6932-1464-468c-9b44-f50ba4d54164", Gs) \
    X(OctHar, "Octave Harp [GS]", "4277138a-978e-403f-ac34-e6c9b613f032", Gs) \
    X(Sanza, "Sanza [GS]", "276b6e83-53f2-4489-baa7-86d6d93910cc", Gs) \
    X(Bodhra, "Bodhran [GS]", "d9e1f632-6f2d-4039-8a96-f77fe98c8430", Gs) \
    X(BodMut, "Bodhran Mute [GS]", "c37db75f-953d-47bf-80c9-a2c240403e08", Gs) \
    X(Didger, "Didgeridoo [GS]", "6485f5b6-3fe2-4062-a2cd-27785fc57f7e", Gs) \
    X(UilPip, "Uilleann Pipe [GS]", "7719b30a-49be-47b7-a6a0-4dc9e6dca85f", Gs) \
    X(UiPiNm, "Uilleann Pipe Nm [GS]", "f5b3e8ed-4306-4d79-ab79-12b2830ccf8b", Gs) \
    X(UiPiOr, "Uilleann Pipe Or [GS]", "fda8b7d9-00d9-4d8d-8120-a88f2d1da21f", Gs) \
    X(ErHuGs, "Er Hu [GS]", "6d96d410-9cdb-4bcf-b09d-da6fb973c894", Gs) \
    X(GaoHu, "Gao Hu [GS]", "c23d9d3a-55e9-4c7d-a1e8-70c07c8174c6", Gs) \
    X(Sha2Gs, "Shanai 2 [GS]", "591718db-276c-4fc7-99fe-3e3a19432c29", Gs) \
    X(PungGs, "Pungi [GS]", "50834cd0-1f0c-4e92-a165-8584fb1d9000", Gs) \
    X(HichGs, "Hichiriki [GS]", "f375042a-725f-496d-884c-d3cbabb15d28", Gs) \
    X(Mizmar, "Mizmar [GS]", "f25b4205-0dfd-4c12-bcff-6e2335edec18", Gs) \
    X(Suona, "Suona [GS]", "6069c31a-1e9b-4e17-82a7-fe8428c1f79e", Gs) \
    X(Suona2, "Suona 2 [GS]", "4d0e05d5-7029-45fb-acbe-3bbd42821222", Gs) \
    X(BonaGs, "Bonang [GS]", "345149f7-1c9f-41fa-9ec4-9b4717f1eae9", Gs) \
    X(Gender, "Gender [GS]", "9e0049c3-c757-4f00-b92c-89a34cdfbdc2", Gs) \
    X(GamGon, "Gamelan Gong [GS]", "28521802-c6de-41a4-911f-d7aee8e26db0", Gs) \
    X(SynGam, "Synth Gamelan [GS]", "a09a5f42-fc0b-410c-8a15-770657ce68f5", Gs) \
    X(JangGu, "Jang Gu [GS]", "62fc8c2b-8ead-4694-83be-77e7a79410e6", Gs) \
    X(Jegoga, "Jegogan [GS]", "0a6c9981-57db-4c9e-a48e-fbdab9d01210", Gs) \
    X(Jublag, "Jublag [GS]", "328b0201-5465-4a97-ad38-bde7948aa6b1", Gs) \
    X(Pemade, "Pemade [GS]", "233979b1-d50b-4be5-bb21-abf14f352024", Gs) \
    X(RaCyGs, "RAMA Cymbal [GS]", "1f740358-7843-4ed1-91e3-90eccdb78662", Gs) \
    X(Kajar, "Kajar [GS]", "2ac6af85-43ea-44c3-8186-a7e99b01196e", Gs) \
    X(Kelont, "Kelontuk [GS]", "bdbf6045-54b0-4b2c-a284-53365be30d53", Gs) \
    X(KeloMt, "Kelontuk Mt [GS]", "6fb716f2-db59-4647-a1aa-593e2a4049d0", Gs) \
    X(KelSid, "Kelontuk Sid [GS]", "307b2546-34cb-45b2-9f04-1c3a75fcc9cd", Gs) \
    X(KopyOp, "Kopyak Op [GS]", "8649e2df-de79-469f-bd22-7e22197508ae", Gs) \
    X(KopyMt, "Kopyak Mt [GS]", "4f05492a-e84d-448b-8c4e-3c3a9f51de88", Gs) \
    X(CenCen, "Ceng Ceng [GS]", "60e6d0e1-3446-41a2-a1a0-64a20231d741", Gs) \
    X(Reyoun, "Reyoung [GS]", "63a27a91-bb08-493b-80cd-2e30a33dc2c5", Gs) \
    X(Kempur, "Kempur [GS]", "43128250-17d3-4d42-b896-a5f9d5f4cc6a", Gs) \
    X(JunCra, "Jungle Crash [GS]", "97ce36f3-9804-4f1c-a93f-342d6e684e18", Gs) \
    X(CraMen, "Crash Menu [GS]", "109b8cc0-3a66-4b39-a339-590280f31324", Gs) \
    X(RiCyMe, "Ride Cymbal Menu [GS]", "de75e0bb-8dee-478b-b10d-957b77818967", Gs) \
    X(RiBeMe, "Ride Bell Menu [GS]", "5185e5fb-4c8c-455c-9fa5-c6b7d7a28ad3", Gs) \
    X(AtarGs, "Atarigane [GS]", "6452d69c-dd60-415f-8934-00c0c14d1d67", Gs) \
    X(Tambou, "Tambourine [GS]", "432034ab-f6c8-47e1-84a7-0c6fe6f628d6", Gs) \
    X(IslMlt, "Island Mlt [GS]", "b28985a7-a6ad-44d0-828b-4a175edec79e", Gs) \
    X(CastGs, "Castanets [GS]", "01369a34-241f-4ca4-93a8-d00748eebf91", Gs) \
    X(Angklu, "Angklung [GS]", "f5d3392e-79eb-4847-83fb-44b326945660", Gs) \
    X(AngRhy, "Angklung Rhythm [GS]", "d0d50204-a7f8-4b7f-909b-8ef677627498", Gs) \
    X(FinSna, "Finger Snaps [GS]", "8b7f723d-b9dc-4d58-b596-46f2f93d5997", Gs) \
    X(HaC909, "909 Hand Clap [GS]", "a1d2b171-68f8-460e-952b-060d7b8a4031", Gs) \
    X(HaClMe, "Hand Clap Menu [GS]", "a74a6389-9ac3-42a0-8b48-b62849703d39", Gs) \
    X(SmaTai, "Small Taiko [GS]", "c34c751b-c640-434b-9706-eb4b66d855ca", Gs) \
    X(CoBDGs, "Concert Bass Drum [GS]", "cb78aff9-7118-4814-b768-a1377c6d26e4", Gs) \
    X(CoBaDM, "Concert Bass Drum Mt [GS]", "adc665d1-6754-432a-a11d-31fd703f9bdd", Gs) \
    X(JuBaDr, "Jungle Bass Drum [GS]", "8573ce45-dae7-438d-907e-4b1d5bc251cc", Gs) \
    X(TeBaDr, "Techno Bass Drum [GS]", "f276239a-a04d-4321-8d30-c8cdfcb0b118", Gs) \
    X(BounGs, "Bounce [GS]", "13455730-8a4b-4759-8aee-293ccb41d1d0", Gs) \
    X(KenWad, "Kendang Wadon [GS]", "a7fcfb92-63fc-4cb2-b2a2-3972e04f9779", Gs) \
    X(Bebaro, "Bebarongan [GS]", "5db1ce5f-c815-474d-80cc-6d1ad98cbd26", Gs) \
    X(Pelego, "Pelegongan [GS]", "544618c6-6d6a-40f2-ae70-1f7d803d9994", Gs) \
    X(Dhola1, "Dholak 1 [GS]", "39e267d3-35fe-42b6-b177-4205aeadded6", Gs) \
    X(Dhola2, "Dholak 2 [GS]", "13932b22-a133-4a2a-a2c7-de4114443a52", Gs) \
    X(JuBaDR, "Jungle Bass Drum Roll [GS]", "7590632f-c622-48a3-97b3-524b3dc3904f", Gs) \
    X(KicMe1, "Kick Menu 1 [GS]", "97e1f6f0-a559-4b3c-88bc-8bfc4147be57", Gs) \
    X(KicMe2, "Kick Menu 2 [GS]", "c783d9fb-f5c9-4a4c-81d5-95163b782d53", Gs) \
    X(KicMe3, "Kick Menu 3 [GS]", "88b2fd02-057f-45e2-a87d-582da7028541", Gs) \
    X(KicMe4, "Kick Menu 4 [GS]", "c54249f6-e88c-4f9f-9a21-487bef87baaf", Gs) \
    X(ReToGs, "Real Tom [GS]", "6be924de-5922-497a-b730-ce55e34108b8", Gs) \
    X(ReaTo2, "Real Tom 2 [GS]", "24cc4f88-78bc-42e5-9a9d-b11572d04b7b", Gs) \
    X(JazTom, "Jazz Tom [GS]", "4a9916ef-3f07-4991-aa92-4196d0664a60", Gs) \
    X(BruTom, "Brush Tom [GS]", "86884179-7daa-4cce-804d-432630e8dc07", Gs) \
    X(MeT2Gs, "Melodic Tom 2 [GS]", "4a847620-5143-4c5c-8a2f-05a4b5e206c1", Gs) \
    X(RoToGs, "Rock Tom [GS]", "9e3918a8-759f-4b6b-b9fb-9731232073bc", Gs) \
    X(RaSnDr, "Rash Snare Drum [GS]", "459bf7de-07f2-47dd-9517-f990d0225824", Gs) \
    X(HoSnDr, "House Snare Drum [GS]", "dd3f1324-7de2-4fae-a7e9-9f94e9f51aef", Gs) \
    X(JuSnDr, "Jungle Snare Drum [GS]", "56bbda60-4011-4d80-a654-d85f33889826", Gs) \
    X(SnD909, "909 Snare Drum [GS]", "58dceb31-45b3-4762-bc39-5ff111abffee", Gs) \
    X(JuSnDR, "Jungle Snare Drum Roll [GS]", "0020fec6-2193-405c-addd-38eb48bd95cb", Gs) \
    X(SnDrM1, "Snare Drum Menu 1 [GS]", "9fecae8e-b024-4350-9936-0808cfc2468b", Gs) \
    X(SnDrM2, "Snare Drum Menu 2 [GS]", "04b8a2f5-f7b4-455c-ae02-371797dd4b26", Gs) \
    X(SnDrM3, "Snare Drum Menu 3 [GS]", "12755c00-abba-4ab4-8c3f-b4c4a173e1ed", Gs) \
    X(SnDrM4, "Snare Drum Menu 4 [GS]", "c836a191-cece-4fff-88c9-ed33ec370301", Gs) \
    X(SnDrM5, "Snare Drum Menu 5 [GS]", "266fb1b1-0e0b-404e-8e04-881df1b79f8a", Gs) \
    X(Tom808, "808 Tom [GS]", "3739366e-75b8-4b6a-b912-63b0d2c91866", Gs) \
    X(ElePer, "Elec Perc [GS]", "0e3abe06-274e-4254-b722-247a4bc9f5ca", Gs) \
    X(SinPer, "Sine Percussion [GS]", "23761d54-f201-4a14-8aba-d770c41218f6", Gs) \
    X(Tom606, "606 Tom [GS]", "9b3305f5-405b-4dc2-b642-b2d8fc67a1f1", Gs) \
    X(Tom909, "909 Tom [GS]", "b7425b5a-5e79-4daa-b4f3-a4850416d3ae", Gs) \
    X(DiT606, "606 Distortion Tom [GS]", "3e236615-a1d6-46a2-a435-a3f511c281bc", Gs) \
    X(ReC2Gs, "Reverse Cymbal 2 [GS]", "882b2dbb-9616-426c-ae05-b77d645a13b8", Gs) \
    X(ReC3Gs, "Reverse Cymbal 3 [GS]", "6e69808b-622d-430e-8a7e-d1b2388d3920", Gs) \
    X(RevCy4, "Reverse Cymbal 4 [GS]", "2e776d10-792d-4088-b919-eb11751777b1", Gs) \
    X(ReS1Gs, "Reverse Snare 1 [GS]", "a1d417ad-706c-4d17-a0a7-6041bcd9e553", Gs) \
    X(ReS2Gs, "Reverse Snare 2 [GS]", "cb78cf04-f978-424f-b1b4-6503f917f3e3", Gs) \
    X(ReK1Gs, "Reverse Kick 1 [GS]", "5e470de3-ce4a-4855-9779-3c0e14576f96", Gs) \
    X(ReCoBD, "Reverse Con Bass Drum [GS]", "45963559-1c60-4af5-a8ce-ebea48fc6fa2", Gs) \
    X(ReT1Gs, "Reverse Tom 1 [GS]", "cadd34fe-0071-4dd5-8283-b9d5927a2a55", Gs) \
    X(ReT2Gs, "Reverse Tom 2 [GS]", "750bdd48-53be-4e03-84e1-1cf92e190d0b", Gs) \
    X(RevTo3, "Reverse Tom 3 [GS]", "93f8a47f-f1e3-479c-9fcb-13ce5a7e9303", Gs) \
    X(RevTo4, "Reverse Tom 4 [GS]", "a5c070ac-bd9f-40a9-ac76-991d833311a2", Gs) \
    X(ReSDM1, "Reverse Snare Drum Menu1 [GS]", "8bb35948-35d3-4a8f-a9e4-45b1335eaf10", Gs) \
    X(ReSDM2, "Reverse Snare Drum Menu2 [GS]", "4b5d60a6-538c-4e5d-b33d-ae74685c2baf", Gs) \
    X(ReSDM3, "Reverse Snare Drum Menu3 [GS]", "d670d436-3f74-4e76-8f58-d63ad9fd78ab", Gs) \
    X(ReBDM1, "Reverse Bass Drum Menu1 [GS]", "ac22ca92-1852-4523-897e-f90018dea486", Gs) \
    X(ReBDM2, "Reverse Bass Drum Menu2 [GS]", "c9d4019d-e87e-4379-85a5-e37eb3e4d3b6", Gs) \
    X(ReBDM3, "Reverse Bass Drum Menu3 [GS]", "fcdf0557-d679-4e53-921b-4af34a6a83d3", Gs) \
    X(ReClMe, "Reverse Clap Menu [GS]", "141dad7b-f15a-4ebe-b5a5-cb535a780f29", Gs) \
    X(GuiCuN, "Guitar Cut Noise [GS]", "bf643368-f566-4140-b658-986f68ec8a8a", Gs) \
    X(StSlGs, "String Slap [GS]", "451911a0-3b7c-4e69-9d3f-cdb8e7a2bbf2", Gs) \
    X(GuCuN2, "Guitar Cut Noise 2 [GS]", "838333e6-f6d8-426b-bd0c-6b54efcff747", Gs) \
    X(DiCuNo, "Distortion Cut Noise [GS]", "87421400-b170-433a-bc00-4c0f86ea5dd2", Gs) \
    X(BaSlGs, "Bass Slide [GS]", "accb499f-17a5-4791-bf52-738297340084", Gs) \
    X(PiScGs, "Pick Scrape [GS]", "11f998bf-f12e-4eb7-8857-d7ea7ff9212f", Gs) \
    X(GuFXMe, "Guitar FX Menu [GS]", "d9bc2876-49cd-4b69-81e3-0ef556a048b9", Gs) \
    X(BarPiz, "Bartok Pizzicato [GS]", "7cb3bffa-e8f9-49e9-8234-ac64d157a2fc", Gs) \
    X(GuiSla, "Guitar Slap [GS]", "f4df270a-3f44-4d36-a90e-4311ebcb70a9", Gs) \
    X(ChorSt, "Chord Stroke [GS]", "7a8a53b5-0665-469c-93f7-87043843f6c5", Gs) \
    X(BiwStr, "Biwa Stroke [GS]", "71ce12d8-f65d-4047-b6e2-ea5c2de47db7", Gs) \
    X(BiwTre, "Biwa Tremolo [GS]", "9beac13d-b8e8-4b6f-a8f6-4ad7c361d5f6", Gs) \
    X(AcBaNM, "Acoustic Bass Noise Menu [GS]", "5048826a-777b-4756-9cc0-2bf808900583", Gs) \
    X(DiGuNM, "Distortion Guitar Noise Menu [GS]", "9c31ae1e-af76-4123-8e54-b7f06aa8d2ce", Gs) \
    X(ElGNM1, "Electric Guitar Noise Menu 1 [GS]", "06ed6ec2-9843-42a0-9328-475231e34df4", Gs) \
    X(ElGNM2, "Electric Guitar Noise Menu 2 [GS]", "8871a73d-f4b3-4973-99f2-76e598fb82e0", Gs) \
    X(GuStMe, "Guitar Stroke Menu [GS]", "2683f985-84f7-4d2e-b82e-26f7611f6924", Gs) \
    X(GuSlMe, "Guitar Slide Menu [GS]", "cf76eb5e-2433-4772-9b3e-c145dc4c11ff", Gs) \
    X(AcBaMN, "Acoustic Bass Mute Noise [GS]", "ac0c62ab-ae9b-4bff-b7f1-7e81e426c1f8", Gs) \
    X(AcBaTN, "Acoustic Bass Touch Noise [GS]", "fc37ec55-7d83-401c-aa06-122fcfbbe52a", Gs) \
    X(AcBaAN, "Acoustic Bass Atack Noise [GS]", "02d94ed4-dc49-412f-afbb-854d4414863e", Gs) \
    X(TeUpNo, "Telecaster Up Noise [GS]", "77c37c9c-23cd-455d-9e31-1c2e1230c64c", Gs) \
    X(TeDoMN, "Telecaster Down Muted Noise [GS]", "30320255-62de-4285-ad6f-45b7bee49ae8", Gs) \
    X(TeUpMN, "Telecaster Up Muted Noise [GS]", "c0351f47-7f67-4f4f-a14f-4d0e9cdad909", Gs) \
    X(TeDoNo, "Telecaster Down Noise [GS]", "a24a84fa-66e3-44d4-a376-4500a1679029", Gs) \
    X(DiGuUN, "Distortion Guitar Up Noise [GS]", "bca65097-7c93-41b7-b301-c7c8f1b6beb0", Gs) \
    X(DiGDN1, "Distortion Guitar Down Noise 1 [GS]", "dc86820b-89de-44c9-8a86-4d8e470432e4", Gs) \
    X(DiGDN2, "Distortion Guitar Down Noise 2 [GS]", "c21cf065-ea14-4b50-8552-d7305bf6e887", Gs) \
    X(DiGuMN, "Distortion Guitar Mute Noise [GS]", "dd44c376-78b4-4376-9ae1-ec69402eac64", Gs) \
    X(GuStN5, "Guitar Stroke Noise 5 [GS]", "0eee28f4-b0d7-45ee-bfff-6ac2468836e8", Gs) \
    X(StGSN1, "Steel Guitar Slide Noise 1 [GS]", "807230fc-ee66-4fce-87ba-745c5ae038f5", Gs) \
    X(StGSN2, "Steel Guitar Slide Noise 2 [GS]", "26815ff4-d4fa-43ee-b6b3-f50c3c7a60e4", Gs) \
    X(StGSN3, "Steel Guitar Slide Noise 3 [GS]", "155e8471-efa6-45a8-958e-d5dc30b9bd8e", Gs) \
    X(StGSN4, "Steel Guitar Slide Noise 4 [GS]", "43b85221-efb6-4122-8a17-4b0912f1a5e6", Gs) \
    X(GuStN1, "Guitar Stroke Noise 1 [GS]", "136f4376-aca1-4bbe-a213-c621eb766d04", Gs) \
    X(GuStN2, "Guitar Stroke Noise 2 [GS]", "f574c6a1-712f-4564-b1d3-9a9736ba8b2a", Gs) \
    X(GuStN3, "Guitar Stroke Noise 3 [GS]", "c052b47b-2c15-44ce-9bb5-128f23350a5f", Gs) \
    X(GuStN4, "Guitar Stroke Noise 4 [GS]", "75eda7d0-658d-4b41-878c-76edd5a88948", Gs) \
    X(FlKCGs, "Flute Key Click [GS]", "b0010bee-77d6-4b73-8dd0-0ad116408f6c", Gs) \
    X(BrNoMe, "Breath Noise Menu [GS]", "fc4f9ee0-6abd-4121-90e6-7e20d23863e4", Gs) \
    X(FluBr1, "Flute Breath 1 [GS]", "f58fcd80-6d52-4ee1-8ce4-63f7b57cf0bc", Gs) \
    X(FluBr2, "Flute Breath 2 [GS]", "160b027a-292d-4049-b70e-8aeb7ce4e858", Gs) \
    X(FluBr3, "Flute Breath 3 [GS]", "c0004990-1f9e-464a-a002-c685ce3313b1", Gs) \
    X(VoxBr1, "Vox Breath 1 [GS]", "769371e0-69fd-491c-bdfd-5dcb0d5272ef", Gs) \
    X(VoxBr2, "Vox Breath 2 [GS]", "3025ed69-0f41-4f5c-a619-1d3dc6e4c9c6", Gs) \
    X(TroNoi, "Trombone Noise [GS]", "ebc1cf54-8f58-494f-857c-5ececc65e5b7", Gs) \
    X(TrumNo, "Trumpet Noise [GS]", "b423a8c5-5443-43c3-bec3-d5e46ac1ee98", Gs) \
    X(RainGs, "Rain [GS]", "a21af920-9b87-45fa-99cc-cca71f3a32e7", Gs) \
    X(ThunGs, "Thunder [GS]", "59936536-6835-47fe-89fb-2d306a5ccdd9", Gs) \
    X(WindGs, "Wind [GS]", "99b13cb3-56a1-4612-aad9-388eec1fa5b6", Gs) \
    X(StreGs, "Stream [GS]", "d50d3700-35ec-48be-89f7-68187e6bcdce", Gs) \
    X(BubbGs, "Bubble [GS]", "4a95479c-e19b-49a4-aae3-3a4ab879cbe0", Gs) \
    X(Wind2, "Wind 2 [GS]", "655a90c3-3606-41c3-8db3-d97880634e37", Gs) \
    X(Cricke, "Cricket [GS]", "98c3210e-a2b9-4def-93d0-24bf268af76e", Gs) \
    X(PinNoi, "Pink Noise [GS]", "4f27d970-f99f-440f-8086-6ec461756d46", Gs) \
    X(WhiNoi, "White Noise [GS]", "6dc51750-aae5-4ab5-b519-1c757211d611", Gs) \
    X(DogGs, "Dog [GS]", "f8f9d218-fa36-4a8b-b716-c38528837edc", Gs) \
    X(HorsGa, "Horse-Gallop [GS]", "4f8d3a2e-6ac6-443e-ade3-e7e26a02b10a", Gs) \
    X(Bird2, "Bird 2 [GS]", "86dee2d8-de1f-4fcb-b614-a803944501cb", Gs) \
    X(KittGs, "Kitty [GS]", "6fae5911-5247-42f2-bd62-1eda0f2ccb76", Gs) \
    X(GrowGs, "Growl [GS]", "ac7ed922-58e6-492e-9cd6-b3f700e7a5bb", Gs) \
    X(Growl2, "Growl 2 [GS]", "1fad60d3-fbc5-4c61-a1b6-5542c7545ac1", Gs) \
    X(FanAni, "Fancy Animal [GS]", "bcf17cfb-deb2-4169-bf3b-f3cd25fd267c", Gs) \
    X(Seal, "Seal [GS]", "ceb546d3-f891-4140-ae08-5f99a04bf421", Gs) \
    X(Telep2, "Telephone 2 [GS]", "24b86f25-8072-4131-8e4a-899b18da88de", Gs) \
    X(DoCrGs, "Door Creaking [GS]", "eda7c191-cf91-423a-8711-e89569a8254c", Gs) \
    X(DoorGs, "Door [GS]", "74bd5c36-aad4-414d-9bf3-65ab29d6fc51", Gs) \
    X(ScraGs, "Scratch [GS]", "2164924b-609d-4ccb-8296-2262fd36f7e1", Gs) \
    X(WinChi, "Wind Chimes [GS]", "c5f27eba-b918-4b24-8cd4-013b553f60ff", Gs) \
    X(Scrat2, "Scratch 2 [GS]", "f572bbfc-b2d3-4bc3-b76f-c1c5d43c969d", Gs) \
    X(ScrKey, "Scratch Key [GS]", "46227492-b02e-44e4-a6ba-0c7aae4bdab2", Gs) \
    X(TapRew, "Tape Rewind [GS]", "4e539cea-9413-4276-9b9c-3e9bc39d5806", Gs) \
    X(PhoNoi, "Phono Noise [GS]", "b32241a6-78c0-4805-9e08-0d9e3ed3707c", Gs) \
    X(MC500B, "MC-500 Beep [GS]", "51755802-e9be-4db5-9831-8f1299e7b107", Gs) \
    X(Scrat3, "Scratch 3 [GS]", "83d3530a-eb0f-46e2-8c26-d37d9d1ac538", Gs) \
    X(Scrat4, "Scratch 4 [GS]", "931a6c75-0e93-45cb-81df-584cf0f2a55d", Gs) \
    X(Scrat5, "Scratch 5 [GS]", "522a8b16-c5a9-467c-a85a-2aec425182d5", Gs) \
    X(Scrat6, "Scratch 6 [GS]", "422f2229-6409-416c-bc08-43c0d2c91244", Gs) \
    X(Scrat7, "Scratch 7 [GS]", "0af4930f-1d05-4333-85fa-a25a89993dca", Gs) \
    X(CaEngi, "Car-Engine [GS]", "0cce2c82-2a0a-475d-af22-e82b531172b9", Gs) \
    X(CaStop, "Car-Stop [GS]", "55dfafbb-9092-4775-8e70-5201c0529d9e", Gs) \
    X(CaPass, "Car-Pass [GS]", "97b00753-4fdf-4860-8663-b5a09f152a65", Gs) \
    X(CarCra, "Car-Crash [GS]", "119992c0-0775-47d8-8c3c-123ce36ce0c2", Gs) \
    X(SireGs, "Siren [GS]", "3bca0851-c702-4dd2-b847-a97825c0a4c5", Gs) \
    X(TraiGs, "Train [GS]", "f5398ed3-c4ec-4b74-9684-0e126169fd44", Gs) \
    X(JetpGs, "Jetplane [GS]", "b51014b0-0482-40d2-9f02-687af5592fbc", Gs) \
    X(StarGs, "Starship [GS]", "821b93c2-949b-4ac0-abc8-db883feba8fc", Gs) \
    X(BuNoGs, "Burst Noise [GS]", "4601159f-4d09-48b8-835f-82d8ecc4cbe7", Gs) \
    X(Calcul, "Calculating [GS]", "74aa0705-f2d1-40f4-bd4d-5e67eb493c51", Gs) \
    X(PerBan, "Percussion Bang [GS]", "2d88ad0e-d68c-4139-b008-eb74b5273b79", Gs) \
    X(Burner, "Burner [GS]", "34e831e6-6cec-469f-b444-1b1fb1ca4215", Gs) \
    X(GlaGla, "Glass & Glam [GS]", "7222aea7-f892-4a18-a7d7-2b8100204f33", Gs) \
    X(IceRin, "Ice Ring [GS]", "e883e699-e535-4d7c-86e0-8fcfcfa5ec0d", Gs) \
    X(OveBlo, "Over Blow [GS]", "bca7022b-cc63-4fab-8109-ca7f436ed67f", Gs) \
    X(CraBot, "Crack Bottle [GS]", "855ecf0d-c6ce-484b-a848-7575a381348f", Gs) \
    X(PouBot, "Pour Bottle [GS]", "a85a8345-fba1-407d-b9da-231e271d1932", Gs) \
    X(Soda, "Soda [GS]", "9e32b848-47f4-4b39-aa7d-653a6a74064a", Gs) \
    X(OpCDTr, "Open CD Tray [GS]", "311c6762-c510-4504-bb94-6e2e13ada724", Gs) \
    X(AudSwi, "Audio Switch [GS]", "df30c0c6-f0d0-4b3c-8905-6f0cedaa62f8", Gs) \
    X(KeyTyp, "Key Typing [GS]", "55d10ed0-75b9-47e7-8144-f16d982d9fb4", Gs) \
    X(SteLo1, "Steam Locomotive 1 [GS]", "b4f53f2a-898b-4ca1-b536-b08e61f2ebd9", Gs) \
    X(SteLo2, "Steam Locomotive 2 [GS]", "b12fd603-6b52-4dae-95c3-643ebd699060", Gs) \
    X(CarEn2, "Car Engine 2 [GS]", "a18a27d0-51c5-49e6-afb0-679ab449d6a5", Gs) \
    X(CarHor, "Car Horn [GS]", "72d88b90-919e-4082-97b7-0593276f1ed5", Gs) \
    X(Boeeee, "Boeeeen [GS]", "300dd012-adcc-492b-9966-9ba3d8d4a30a", Gs) \
    X(RaiCro, "Railway Crossing [GS]", "a10f65f7-e928-475c-a660-752239f14949", Gs) \
    X(Compre, "Compresser [GS]", "7967d142-0c00-4ab1-a01f-070e35b40a92", Gs) \
    X(SwoBoo, "Sword Boom! [GS]", "9f0c2b40-4ff8-4571-9741-3b299bd98052", Gs) \
    X(SwoCro, "Sword Cross [GS]", "c38ce7ac-36f7-42dc-954c-d04086c05e9f", Gs) \
    X(Stab1, "Stab! 1 [GS]", "902b43f7-455b-46f2-8190-77e6e00b2d52", Gs) \
    X(Stab2, "Stab! 2 [GS]", "9174f906-cc98-492b-9814-c23a7a170576", Gs) \
    X(LaugGs, "Laughing [GS]", "a4bf9151-6558-4f37-829d-30f846bfd37f", Gs) \
    X(ScreGs, "Screaming [GS]", "70d3d5a0-d444-4d12-97bd-12a527d495fd", Gs) \
    X(PuncGs, "Punch [GS]", "91ca4be9-0e04-478e-8030-d65e4c6261d9", Gs) \
    X(HeBeGs, "Heart Beat [GS]", "101a11d4-8e0b-426c-a851-d8cb07086e8f", Gs) \
    X(FootGs, "Footsteps [GS]", "696ed4f5-5605-4313-b04f-980bd72de9e7", Gs) \
    X(App2Gs, "Applause 2 [GS]", "c2b6af1c-5ac5-46b4-9220-d03e6745455a", Gs) \
    X(SmaClu, "Small Club [GS]", "88e098c8-7648-424b-a5ac-288b54f94df7", Gs) \
    X(AppWav, "Applause Wave [GS]", "d9c1ae7f-22bf-4c83-9303-99b6a3b6a82b", Gs) \
    X(BabLau, "Baby Laughing [GS]", "0be3e6d8-9807-4155-9702-89e5f9f65c43", Gs) \
    X(VoiOne, "Voice One [GS]", "e2a483e9-f2cf-4165-9ae0-3f3c12f8b09b", Gs) \
    X(VoiTwo, "Voice Two [GS]", "41c64bf5-a5b6-4fd2-bbe4-4ae7b43b7735", Gs) \
    X(VoiThr, "Voice Three [GS]", "9b319c2a-ef33-45a3-ad40-4f6759edddb0", Gs) \
    X(VoiTah, "Voice Tah [GS]", "78383672-7b8b-4b09-b2d5-f944449830ca", Gs) \
    X(VoiWhe, "Voice Whey [GS]", "3afdea98-75d8-4e21-8637-240db861cc14", Gs) \
    X(VoiKik, "Voice Kikit [GS]", "d7bbcade-f4e0-4101-9e04-6f792781d4fd", Gs) \
    X(VoiCom, "Voice ComeOn [GS]", "79a731be-3e48-4395-a52e-f5344922d392", Gs) \
    X(VoiAou, "Voice Aou [GS]", "9e43b271-8dad-4ac5-8ba4-be06d7455fe2", Gs) \
    X(VoiOou, "Voice Oou [GS]", "998cb137-a878-4b2a-8002-11f7fab82716", Gs) \
    X(VoiHie, "Voice Hie [GS]", "a1f60390-081c-4d00-8bfc-70baa6b25454", Gs) \
    X(MaGuGs, "Machine Gun [GS]", "64c2693d-8620-4765-9869-53d7c95428d0", Gs) \
    X(LaseGs, "Lasergun [GS]", "9df0bf92-144e-4ab8-8907-ca3232b9ef27", Gs) \
    X(ExplGs, "Explosion [GS]", "c5408d0e-1a37-4ca9-8d0d-d2ea435266b5", Gs) \
    X(Erupti, "Eruption [GS]", "90000b7c-8736-412c-a032-58c8c2ac0dde", Gs) \
    X(BigSho, "Big Shot [GS]", "f259cf7d-7b74-447d-9eb9-d01ba42e8df2", Gs) \
    X(Explo2, "Explosion 2 [GS]", "f391b2e7-1473-4dff-9399-5be9981261e9", Gs) \
    /* XG */ \
    X(GrPiKS, "Grand Piano KSP [XG]", "e01abb9c-5959-4941-b173-249bfd300e47", Xg) \
    X(GrPiDa, "Grand Piano Dark [XG]", "3348e6b4-5765-4602-8aea-ff601408cf90", Xg) \
    X(MeGrPi, "Mellow Grand Piano [XG]", "379efe58-2ea7-413e-9d82-60bd3505f5a6", Xg) \
    X(PianSt, "Piano Strings [XG]", "b6aa5fba-49a6-4148-8960-464e5aa4443a", Xg) \
    X(DrePia, "Dream Piano [XG]", "cb11a737-5010-4d15-a486-c99f9ad4fc0a", Xg) \
    X(CoGrPi, "Concert Grand Piano [XG]", "d988a66f-b5ea-438f-a961-98aa50be226e", Xg) \
    X(CoGrPK, "Concert Grand Piano KSP [XG]", "ac5ee9fc-748f-4718-b1b8-71afe9ed07c4", Xg) \
    X(DoCoGr, "Double Concert Grand [XG]", "f22b97c1-3ca6-4882-9617-0204cdf26a3f", Xg) \
    X(MiGrP1, "MIDI Grand Piano 1 [XG]", "15f172e3-a9fd-4798-8460-21e547108c76", Xg) \
    X(MiGrP2, "MIDI Grand Piano 2 [XG]", "758ffc1f-8130-4be9-96b5-30a66bce8ba4", Xg) \
    X(OlAcPi, "Oldest Acoustic Piano [XG]", "63d77082-c245-4fd0-94cb-39d8f264e37f", Xg) \
    X(BrPiKS, "Bright Piano KSP [XG]", "289605d5-4db7-474d-9b71-937a2761b307", Xg) \
    X(StBrPi, "Stereo Bright Piano [XG]", "7a497d6d-109f-43c1-b656-bc4082f3bca5", Xg) \
    X(ReBrPi, "Resonant Bright Piano [XG]", "5576f265-9c75-4d59-b7c7-668e4b16c8f5", Xg) \
    X(DeBrPi, "Detuned Bright Piano [XG]", "a7bd9709-a730-4c56-82bb-0b702ff6b911", Xg) \
    X(SyPaPi, "Synth Pad Piano [XG]", "96d9e5a9-7a4e-4008-8730-d840fe8af40b", Xg) \
    X(BrCoGr, "Bright Concert Grand [XG]", "e65fea35-f983-4977-9e3d-40de2d50b3ea", Xg) \
    X(BrCoGK, "Bright Concert Grand KSP [XG]", "ecf5e711-19bb-4851-ab45-364486a63a2e", Xg) \
    X(MiGrP3, "MIDI Grand Piano 3 [XG]", "e45cb32c-f71e-4143-890b-f1ea34cd14a0", Xg) \
    X(MiGrP4, "MIDI Grand Piano 4 [XG]", "0c6a95e6-abe5-47ae-8eb1-9d15d8d77b47", Xg) \
    X(OldPia, "Old Piano [XG]", "316e87e2-3122-4193-8dfb-01612b8c387f", Xg) \
    X(ElGrPK, "Electric Grand Piano KSP [XG]", "90910738-a34c-4ed3-a914-159d2308b14f", Xg) \
    X(DeCP80, "Detuned CP80 [XG]", "d7afb471-56fe-4a19-83ad-8dc135c09f7d", Xg) \
    X(SyntCP, "Synth CP [XG]", "eef8482e-3343-4eab-b722-0e129a9a288e", Xg) \
    X(LayCP1, "Layered CP 1 [XG]", "4d5f4cde-dfb3-4a1a-9251-8f6782c709e9", Xg) \
    X(LayCP2, "Layered CP 2 [XG]", "16b4b406-cbd9-41da-8329-4da4e9fbdfd6", Xg) \
    X(HoToPK, "Honky-tonk Piano KSP [XG]", "cfc90fc1-1419-4b86-9870-19cde291af68", Xg) \
    X(ElPi1K, "Electric Piano 1 KSP [XG]", "8b9112d6-e03e-49b6-bd53-82fd14804475", Xg) \
    X(MeElP1, "Mellow Electric Piano 1 [XG]", "3174ad94-d6a1-49be-bff3-78f0bf2a18bc", Xg) \
    X(ChElP1, "Chorus Electric Piano 1 [XG]", "f2576510-7ff3-4b0f-acbf-06200cf9f2ce", Xg) \
    X(HaElPi, "Hard Electric Piano [XG]", "3ce7a18f-f84e-41b8-bcd1-81dcf6f514f7", Xg) \
    X(VeCEP1, "Velocity Crossfade Electric Piano 1 [XG]", "430d5a85-e148-433d-a048-252f574ec055", Xg) \
    X(ElP601, "60's Electric Piano 1 [XG]", "035ab9ae-885c-4df3-9376-6ffaea62b157", Xg) \
    X(OlElPi, "Old Electric Piano [XG]", "014bf43b-ca1e-4bc6-88b9-7fa431145d0e", Xg) \
    X(Tribec, "Tribecca [XG]", "de1ad0dc-4dbe-46dc-b0aa-d7cfa68ef4fd", Xg) \
    X(Diplo1, "Diploid 1 [XG]", "788703b8-6490-4d1c-8781-0d8a4a091808", Xg) \
    X(Flops, "Flops [XG]", "6da4df7f-51b0-45ea-bf7b-292bc8a71fbd", Xg) \
    X(Soho, "Soho [XG]", "0d953507-7fc9-47f1-bebd-ce6f471b9e99", Xg) \
    X(FloDet, "Flops Detuned [XG]", "cfc48798-79fb-47fb-8f8c-5bd2f0add401", Xg) \
    X(Diplo2, "Diploid 2 [XG]", "b71a7c6e-8352-4f1a-9c39-f4b35c078ede", Xg) \
    X(Brookl, "Brooklyn [XG]", "75718454-0e5d-46e3-820e-49cb5c64bccc", Xg) \
    X(Diplo3, "Diploid 3 [XG]", "1eedd5ce-a115-4f65-af96-ac19c2dd8d33", Xg) \
    X(PhunDX, "Phunky DX [XG]", "8e2942d8-5b95-4a39-ad9b-25365f2a2441", Xg) \
    X(NasaDX, "Nasal DX [XG]", "bb29ff1c-7f1a-46b0-bf14-729fc79bf9b9", Xg) \
    X(NaDXDe, "Nasal DX Detuned [XG]", "3e098c43-ea5b-4274-8872-2d0b38096a54", Xg) \
    X(Din, "Din [XG]", "c14a06cb-fd2e-42b4-b020-7c52d4b7e8c4", Xg) \
    X(WaElP4, "4 Way Electric Piano [XG]", "7fd6416e-b470-46fe-a3c5-2ca73b1339eb", Xg) \
    X(EaElPi, "Easy Electric Piano [XG]", "1e30a36e-3e48-4582-b328-b282c45aad5e", Xg) \
    X(SiElPi, "Sine Electric Piano [XG]", "231a9eb2-cee9-4243-bf7d-c14f2a0e6f5f", Xg) \
    X(CheElP, "Cheap Electric Piano [XG]", "b1429ede-b09f-4422-919c-12e24d566bb4", Xg) \
    X(ElPi2K, "Electric Piano 2 KSP [XG]", "a4c62314-acb4-4164-861e-5dafa028ca3a", Xg) \
    X(ChElPD, "Chorus Electric Piano Decay [XG]", "509751e3-f919-4d1d-910a-9b59cc679100", Xg) \
    X(ChElP2, "Chorus Electric Piano 2 [XG]", "4148333e-ef60-4629-bb9d-e2460e5537a4", Xg) \
    X(DXElPH, "DX Electric Piano Hard [XG]", "6240ff92-1f64-4f7c-afe3-9b6711c12ad7", Xg) \
    X(DXLege, "DX Legend [XG]", "1820eda7-dd1e-49d1-9476-21df14118dc1", Xg) \
    X(DXPhEP, "DX Phase Electric Piano [XG]", "311de70e-7786-4e8f-b8d7-dff87b8090ee", Xg) \
    X(DXAnEP, "DX + Analog Electric Piano [XG]", "63eb2a66-8587-4b18-83fe-1f244d7b99c0", Xg) \
    X(DXKoEP, "DX Koto Electric Piano [XG]", "7a68500d-c8a4-4966-aaf9-243e524a9ac1", Xg) \
    X(VeCEP2, "Velocity Crossfade Electric Piano 2 [XG]", "1440f48a-e138-44c8-b4ee-438aa4f78d27", Xg) \
    X(ChElPK, "Chorus Electric Piano KSP [XG]", "b5ae7800-0f1f-4bb9-bf86-0e69e909a020", Xg) \
    X(DXMall, "DX Mallet [XG]", "2aab5c16-a946-4f40-9d24-6eb54205d6b7", Xg) \
    X(Shirak, "Shirakawa [XG]", "f5e0db5c-3fc2-4d31-9263-aa31d5121c98", Xg) \
    X(OlElPT, "Old Electric Piano Tine [XG]", "1a25e8ce-a8f5-4ab4-87cd-7f675efabc7b", Xg) \
    X(Flips, "Flips [XG]", "d0572a59-cc07-4785-8d11-d57bae720544", Xg) \
    X(FliDet, "Flips Detuned [XG]", "9eeb5635-f3b9-4822-828d-f5d9e5e2ae6d", Xg) \
    X(Flicks, "Flicks [XG]", "56f03318-2335-446d-a8ff-9becbbc79b2a", Xg) \
    X(FlicDe, "Flicks Detuned [XG]", "f2108fef-3f89-4c2d-8ec3-5a6dde69e09e", Xg) \
    X(BrigDX, "Bright DX [XG]", "bffb702c-1c34-49e6-9e75-9724e0beafb2", Xg) \
    X(BrDXDe, "Bright DX Detuned [XG]", "659f1cfb-c400-4b65-9ffe-9b8712a9f563", Xg) \
    X(Kitaya, "Kitayama [XG]", "b1f5ea12-eec8-46b6-b176-69aeabb641d7", Xg) \
    X(Turnp1, "Turnpike 1 [XG]", "74106745-cf97-488a-bd08-6e1b058cea80", Xg) \
    X(Turnp2, "Turnpike 2 [XG]", "f57efa01-5dc8-48ef-b588-94d0899a2316", Xg) \
    X(Cerrit, "Cerritos [XG]", "689cef38-5c82-4f86-8283-66289f0343ef", Xg) \
    X(Sunset, "Sunset [XG]", "918a1ffe-763d-4bf6-892a-fcf42e7a296e", Xg) \
    X(SoftDX, "Soft DX [XG]", "428d06a8-757d-41a6-beb4-732ddb4cc36a", Xg) \
    X(ResoDX, "Resonant DX [XG]", "97856471-48bc-493b-b7ba-8ebad58a6122", Xg) \
    X(PierDX, "Piercing DX [XG]", "5f5d447d-f1b6-4a47-86c3-3dfb9e68ee1a", Xg) \
    X(ShivDX, "Shivering DX [XG]", "4bdcd373-6706-474e-8d89-af2bf5fca34b", Xg) \
    X(ShDXPl, "Shivering DX Plus [XG]", "4237d4fa-d5e3-4f10-aeef-1c42f811944e", Xg) \
    X(RattDX, "Rattling DX [XG]", "f94d5235-ac78-494e-baad-af3e9d8afe8f", Xg) \
    X(RaDXPl, "Rattling DX Plus [XG]", "935e07e1-edf5-48df-bde6-684d1c112183", Xg) \
    X(TinkDX, "Tinker DX [XG]", "d401379b-eb0d-4e72-a80a-41dc7db89d22", Xg) \
    X(TiDXPl, "Tinker DX Plus [XG]", "f8b0ac86-7fc7-4f45-b19f-09f18d490235", Xg) \
    X(HarKSP, "Harpsichord KSP [XG]", "cbf86597-a847-441f-ac74-21d1cfbde1b7", Xg) \
    X(Har2Xg, "Harpsichord 2 [XG]", "a5d583ce-6573-4a1f-8408-1f8cef9ed898", Xg) \
    X(HarDet, "Harpsichord Detune [XG]", "000b79da-bc98-4fb7-b41a-af49261863a9", Xg) \
    X(Har3Xg, "Harpsichord 3 [XG]", "eb56ca0f-0297-44f4-82c7-0a42848b6e28", Xg) \
    X(EleHar, "Electric Harpsichord [XG]", "a8742884-9bbf-4490-a0b9-1ecfc6d0f7ae", Xg) \
    X(SyHaXg, "Synth Harpsichord [XG]", "dcf7ece8-3c68-4e26-be0b-3f4b82576213", Xg) \
    X(ClaKSP, "Clavi KSP [XG]", "d89de54a-1ca6-4a5b-a31a-982ea442e467", Xg) \
    X(ClaWah, "Clavi Wah [XG]", "74b7ddf7-92cd-4966-9c82-b417249f7cd7", Xg) \
    X(CosCla, "Cosmic Clavi [XG]", "1d2450d5-1447-429f-93e9-0e28bf230a6e", Xg) \
    X(PulCla, "Pulse Clavi [XG]", "4343cdb8-4274-405c-be4a-0f075fb97a60", Xg) \
    X(PieCla, "Pierce Clavi [XG]", "cf910a8c-adb0-4f7b-b215-dc14ec125dd0", Xg) \
    X(CleCla, "Clear Clavi [XG]", "4cced40f-16f2-41bf-9c4d-5d683856e55c", Xg) \
    X(SweCla, "Sweep Clavi [XG]", "ed55a74b-6ed1-4856-bbe8-a41512c2eed1", Xg) \
    X(SynCla, "Synth Clavi [XG]", "1c9c7727-06c1-42f3-a561-8f292b2921ff", Xg) \
    X(SupCla, "Super Clavi [XG]", "f06bc449-e541-4744-90b0-155670fc8450", Xg) \
    X(GuiCla, "Guitar Clavi [XG]", "50ba60fb-43c9-4efe-9130-fb130e886747", Xg) \
    X(HarPlu, "Hardy Pluck [XG]", "24f60422-e504-4c7a-8369-96ecca602684", Xg) \
    X(HaPlPl, "Hardy Pluck Plus [XG]", "1cd9bfb7-7ff6-4dc4-a62b-56c2d1ed8af1", Xg) \
    X(FMClDo, "FM Clavi Double [XG]", "115126a9-f8ce-427f-9c78-972fe5834f18", Xg) \
    X(RobCla, "Robot Clavi [XG]", "562e349e-9f54-41a2-a62c-493a79bad4d9", Xg) \
    X(FMCele, "FM Celesta [XG]", "2bf7a31a-1e4c-46ea-bbcc-7ea073ce82a5", Xg) \
    X(Orgel, "Orgel [XG]", "16a61a7b-35ca-4105-abbd-7e3711e527b3", Xg) \
    X(SmaOrg, "Small Orgel [XG]", "b22d30a9-990f-45a6-939e-70793d6b81e0", Xg) \
    X(VibKSP, "Vibraphone KSP [XG]", "9a33220e-88ab-4a67-874b-e0f252d19ce9", Xg) \
    X(HarVib, "Hard Vibraphone [XG]", "142101a7-1c66-4eb8-bfc0-2d65094a0c37", Xg) \
    X(MarKSP, "Marimba KSP [XG]", "24ac1cbf-5a69-481d-a553-268f9594f28c", Xg) \
    X(SinMar, "Sine Marimba [XG]", "0dc8462d-fcb2-4710-beea-78a05c6a0d62", Xg) \
    X(Balafo, "Balafon [XG]", "499d585f-7d9d-4080-9cb9-679befa296ac", Xg) \
    X(Balimb, "Balimba [XG]", "cc22b163-4271-41ae-818c-ac436fd62103", Xg) \
    X(LoDrum, "Log Drums [XG]", "03bfc335-07bb-447a-8e06-22846ce41f7d", Xg) \
    X(ChuBel, "Church Bells [XG]", "f8de8aa7-9d02-4910-8f78-9be31db563fc", Xg) \
    X(CariXg, "Carillon [XG]", "853bd5f7-c28a-4621-bdbe-1991653a8b12", Xg) \
    X(Dulci2, "Dulcimer 2 [XG]", "84a7b5de-d857-4613-8700-4685ad3cc5ef", Xg) \
    X(CimbXg, "Cimbalom [XG]", "3be14189-519d-4798-8354-527a4f332f5b", Xg) \
    X(Santur, "Santur [XG]", "c650b221-f915-41bb-bca9-ca8b16836962", Xg) \
    X(YaQiXg, "Yang Qin [XG]", "b5f458b7-6f94-4ad5-8e93-81a5eaa2e79d", Xg) \
    X(StDrOr, "Stereo Drawbar Organ [XG]", "f363513a-4481-4bcb-982a-d08c63e8e067", Xg) \
    X(DeDOXg, "Detuned Drawbar Organ [XG]", "07aa2540-6896-4335-8d3c-8f970ad0acdd", Xg) \
    X(DrO601, "60's Drawbar Organ 1 [XG]", "19134813-c127-4575-baa8-7db4977be4d0", Xg) \
    X(DrO602, "60's Drawbar Organ 2 [XG]", "7c495800-61ce-4a08-b6b9-1b04e15aff5f", Xg) \
    X(DrO701, "70's Drawbar Organ 1 [XG]", "99657377-1f25-438b-8be8-55b74f239984", Xg) \
    X(DrO2Xg, "Drawbar Organ 2 [XG]", "488fd786-6779-49b7-bd1a-b74eb735878c", Xg) \
    X(DrO603, "60's Drawbar Organ 3 [XG]", "85a48dad-5754-42c8-96f4-8c49f5d91438", Xg) \
    X(EvBOXg, "Even Bar Organ [XG]", "87f3f15f-a74d-46f6-aa34-acffed9a40a7", Xg) \
    X(N23O16, "16+2\"2/3 Organ [XG]", "b916e0f6-4799-492e-9fba-350314791279", Xg) \
    X(OrBaXg, "Organ Bass [XG]", "746f622b-7915-4eef-81d4-fffd17f7fd77", Xg) \
    X(DrOr70, "70's Drawbar Organ [XG]", "40ca990c-40fd-4550-8a35-3f793bc4427b", Xg) \
    X(CheeOr, "Cheezy Organ [XG]", "3fbd538c-1ca2-49d7-a431-fda541de6169", Xg) \
    X(DraOr3, "Drawbar Organ 3 [XG]", "d98808b6-c226-4894-9fe2-9ec9eb047718", Xg) \
    X(StaOrg, "Stadium Organ [XG]", "839d2fc9-dc33-4faf-8105-8dc56ea270fe", Xg) \
    X(StaOr2, "Stadium Organ 2 [XG]", "ccf3c0da-a300-4064-8937-8bfef345e9a9", Xg) \
    X(GosOrg, "Gospel Organ [XG]", "f7a84f66-45bb-4a95-873e-f7108c15ab00", Xg) \
    X(ClGoOr, "Click Gospel Organ [XG]", "cb3b227a-61cf-456b-a6fd-12f9d1e35479", Xg) \
    X(ChaOrg, "Chapel Organ [XG]", "aef9ee16-bd33-477b-b534-1e01b9630e95", Xg) \
    X(DimChO, "Dim Chorus Organ [XG]", "28655aee-98c0-4ad8-b42d-c169fe5b275a", Xg) \
    X(DawOrg, "Dawn Organ [XG]", "94964cb3-7a7a-4996-bebb-1f7b1071781a", Xg) \
    X(Mellor, "Mellorgan [XG]", "7213d476-a6e8-4955-9c85-e2d5a6d163ab", Xg) \
    X(Fuzzor, "Fuzzorgan [XG]", "4c0799d1-5d81-4b51-be0e-9157597c6b28", Xg) \
    X(FMOrXg, "FM Organ [XG]", "9387085a-d2bc-4f64-8d24-3ca3b380f171", Xg) \
    X(DrO703, "70's Drawbar Organ 3 [XG]", "aef9c84b-6469-4081-ac6f-2842494c0f2d", Xg) \
    X(MooOrg, "Mood Organ [XG]", "1e3b5776-c5cd-4176-ab7f-0b8039a0452b", Xg) \
    X(PeO701, "70's Percussive Organ 1 [XG]", "859645d0-cdbe-4814-9c29-a83dcb258e1b", Xg) \
    X(DePOXg, "Detuned Percussive Organ [XG]", "65ca71e6-0615-434d-97ea-efef5a26360e", Xg) \
    X(LigOrg, "Light Organ [XG]", "a7cea116-6ebc-4a93-8a6d-4fe23add2a39", Xg) \
    X(PeO2Xg, "Percussive Organ 2 [XG]", "4d0b00b9-1019-4c3b-91e5-0c18e2ac435d", Xg) \
    X(JaOrXg, "Jazz Organ [XG]", "52628c13-8b16-4d14-9a37-08538e7d6f4a", Xg) \
    X(WaJaOr, "Warm Jazz Organ [XG]", "d271ab61-ef58-45b3-bac8-a05643ef6c8d", Xg) \
    X(CliOrg, "Click Organ [XG]", "330f117f-0228-455d-9472-b0d98b3e53e6", Xg) \
    X(GraOrg, "Grace Organ [XG]", "86d49946-2a33-4c69-a401-e8abd61d0ab6", Xg) \
    X(CruGra, "Crunchy Grace [XG]", "86b5b08e-cb62-4428-b366-ba089585453a", Xg) \
    X(DiClOr, "Dim Click Organ [XG]", "ef94dbc2-d582-4659-bb22-1f652ca3911f", Xg) \
    X(DusOrg, "Dusk Organ [XG]", "42c49d09-abbb-410f-8f48-2545a271a175", Xg) \
    X(FMClOr, "FM Click Organ [XG]", "04df09ab-f90d-45af-ba97-0b8f308d9300", Xg) \
    X(SpoOrg, "Spoony Organ [XG]", "ffed839c-7d7b-4b09-860f-c25c5877f175", Xg) \
    X(SuRoOr, "Super Rotary Organ [XG]", "ad824cd9-db4d-4e3f-a337-1b6d46dc43f8", Xg) \
    X(LoFiOr, "Lo Fi Organ [XG]", "eaaf5474-b920-4291-bd04-0760ff5ad6cb", Xg) \
    X(BeeOrg, "Beep Organ [XG]", "5db489a2-6670-4f63-849a-f81d7d9a359b", Xg) \
    X(BelOrg, "Belief Organ [XG]", "64c4b6c2-a118-4a22-bcbd-23d8a128ac25", Xg) \
    X(SnaOrg, "Snap Organ [XG]", "b1ef80da-2c40-46ec-911f-528bc21e4759", Xg) \
    X(RotOrg, "Rotary Organ [XG]", "481c0dbd-db52-4ed9-a36a-b07e04d335c9", Xg) \
    X(SlRoOr, "Slow Rotary Organ [XG]", "fbb97698-0a05-4402-8145-80077cbe6ee6", Xg) \
    X(FaRoOr, "Fast Rotary Organ [XG]", "4e00c658-5490-41c7-8b5c-e3f51b044909", Xg) \
    X(GlRoOr, "Glacial Rotary Organ [XG]", "aee1b959-63b9-47ce-a272-2fb712239ccc", Xg) \
    X(ChO3Xg, "Church Organ 3 [XG]", "4ff45c23-f972-4490-a406-1c2b745560c0", Xg) \
    X(ChO2Xg, "Church Organ 2 [XG]", "8b0e3e01-894b-4741-9846-bdac93e2b455", Xg) \
    X(NoDaOr, "Notre Dame Organ [XG]", "e01e944b-5634-4aba-9c45-496fb2fd0493", Xg) \
    X(OrFlXg, "Organ Flute [XG]", "611d3061-ba03-4415-a5f4-0887cadd3f46", Xg) \
    X(TrOrFl, "Tremolo Organ Flute [XG]", "bd0f7a68-74b7-407d-b1e3-f4a91b9429c4", Xg) \
    X(ReOrDe, "Reed Organ Detuned [XG]", "2a73bc95-6831-468f-9985-8018e2c486e1", Xg) \
    X(PuOrXg, "Puff Organ [XG]", "ee4218a7-ab48-4835-a142-cc647bec13e8", Xg) \
    X(SyReDO, "Synth Reed Dark Organ [XG]", "f86177d6-ca49-42ee-9bc8-3a8019a0ec9e", Xg) \
    X(AccoIt, "Accord It [XG]", "a4f1fb25-2571-4c4f-950b-07517eae11ea", Xg) \
    X(Haa2Xg, "Harmonica 2 [XG]", "b935d3ed-b4d4-4872-a160-e67a855f0b7b", Xg) \
    X(TanAc2, "Tango Accordion 2 [XG]", "0246673f-934f-4ffd-8acd-1cde6d31f16e", Xg) \
    X(TigAcc, "Tight Accordion [XG]", "e9dbe709-1813-43f9-b140-2647f2805483", Xg) \
    X(TiAcDe, "Tight Accordion Detuned [XG]", "3d931a5c-7c70-4a21-be97-9b1799a1402c", Xg) \
    X(NylGu2, "Nylon Guitar 2 [XG]", "18b142ab-778a-47ac-8a26-ef3655418532", Xg) \
    X(NylGu3, "Nylon Guitar 3 [XG]", "5567a657-f270-4616-b136-ef540da0476e", Xg) \
    X(NyGuDe, "Nylon Guitar Detuned [XG]", "65f8b184-4cff-47fa-bffd-a4431e9ae307", Xg) \
    X(Waysid, "Wayside [XG]", "d7ec9f1c-1311-4835-a0ee-34aeaa8b4a8c", Xg) \
    X(VeGuHa, "Velocity Guitar Harmonics [XG]", "d0b1e6fe-6e2f-4bd9-a357-f930474c9290", Xg) \
    X(SpaGui, "Spanish Guitar [XG]", "08c6489a-6541-4f5d-8f2f-ee5c1ad5158a", Xg) \
    X(SpGuHa, "Spanish Guitar Hard [XG]", "49e21507-03b5-436b-b97a-ccb3a5948be7", Xg) \
    X(SpGuMe, "Spanish Guitar Mellow [XG]", "9e4fe48a-e2f4-4fa4-b824-1e11de20299e", Xg) \
    X(SpGuDe, "Spanish Guitar Decay [XG]", "cf8fd19a-4f96-4641-ae73-2d916b1068d7", Xg) \
    X(UkulXg, "Ukulele [XG]", "cc3a842a-e352-4f28-bafc-f870f314feac", Xg) \
    X(SteGu2, "Steel Guitar 2 [XG]", "b02b6c84-b351-4346-b07f-af4819de46f5", Xg) \
    X(StGuDe, "Steel Guitar Detuned [XG]", "3e5374a4-90df-4622-a7b1-547327f053e4", Xg) \
    X(SG12Xg, "12-string Guitar [XG]", "3f834bbe-9d01-44bb-a333-7e9e3f091f48", Xg) \
    X(NyStGu, "Nylon & Steel Guitar [XG]", "d894eac4-18fc-4a53-ba11-f9cdfe795c3b", Xg) \
    X(SGBSXg, "Steel Guitar with Body Sound [XG]", "23cc4471-11f2-4d27-ac24-0601769b1111", Xg) \
    X(NasGui, "Nashville Guitar [XG]", "8dc09242-dfaf-4f03-9832-d3f4c4e25c92", Xg) \
    X(NaReGu, "Nashville Resonant Guitar [XG]", "9226500c-afa8-4b94-bbba-09415fba2c44", Xg) \
    X(Na12Gu, "Nashville 12 Guitar [XG]", "9baecde5-6c7d-4241-8998-de7da348594a", Xg) \
    X(OlSaGu, "Old Sample Guitar [XG]", "d358bc4d-16eb-4576-9242-461c4695b69b", Xg) \
    X(MandXg, "Mandolin [XG]", "532cb118-c51d-4c31-b20f-aa49b4cc4727", Xg) \
    X(ManEns, "Mandolin Ensemble [XG]", "31f96105-5a68-4ef1-8532-93c14362630d", Xg) \
    X(MeGuXg, "Mellow Guitar [XG]", "cbfbc39b-0aa0-45c7-979f-f04c2643568a", Xg) \
    X(JaAmGu, "Jazz Amp Guitar [XG]", "d006e5b8-fc1e-426b-b099-f836f4e1d0ec", Xg) \
    X(OrgGui, "Organ Guitar [XG]", "170781a6-bbd7-443c-9a83-8d2856f44db2", Xg) \
    X(OctPla, "Octave Plate [XG]", "c8b6d2d4-7a64-4b4b-b505-de71405bed29", Xg) \
    X(SuJaMG, "Super Jazz Middle Guitar [XG]", "ed8dce36-3714-4f84-96c7-251a5bb50d05", Xg) \
    X(SuJaBG, "Super Jazz Bridge Guitar [XG]", "c2cfb2b3-5305-40ef-972f-3263751f9452", Xg) \
    X(SuJaDG, "Super Jazz Detuned Guitar [XG]", "8afa9fb5-48f0-4fa3-b524-bb34208cf37c", Xg) \
    X(SuJaRG, "Super Jazz Resonant Guitar [XG]", "0f618074-f18d-476f-bfb0-75880abe07b2", Xg) \
    X(DXJaGu, "DX Jazz Guitar [XG]", "eb3423e2-805d-4f50-b884-731fcc109711", Xg) \
    X(DXJaGD, "DX Jazz Guitar Detuned [XG]", "b6acf55f-7e0c-4fb7-8c1c-50498a47e923", Xg) \
    X(PuJaGu, "Pulse Jazz Guitar [XG]", "ab9e26d5-00cd-42bc-9ee3-ff2f830028a2", Xg) \
    X(RoNeGu, "Roughcaster Neck Guitar [XG]", "e6726c56-e228-4a74-ace5-3a3590493d56", Xg) \
    X(RoMiGu, "Roughcaster Middle Guitar [XG]", "4ce9b690-e76f-4439-8848-26a1bb411160", Xg) \
    X(PeSGXg, "Pedal Steel Guitar [XG]", "fe29b6f4-73b2-44ef-8d0c-7066832f2b03", Xg) \
    X(ChGuXg, "Chorus Guitar [XG]", "df974b50-1a06-4669-a36a-ecba960b4a55", Xg) \
    X(ChGuLi, "Chorus Guitar Light [XG]", "479fe045-ce4b-4cf8-a17d-cbfca6bacce8", Xg) \
    X(CleGu2, "Clean Guitar 2 [XG]", "138cf17a-58c6-455d-a593-a49e507a2d32", Xg) \
    X(MiTGXg, "Mid Tone Guitar [XG]", "f53364f8-754f-456c-9774-6bef9a47e7e6", Xg) \
    X(MiToGS, "Mid Tone Guitar Stereo [XG]", "6a4ace21-c6e5-4bfb-92de-262ac029c02f", Xg) \
    X(NasaGu, "Nasal Guitar [XG]", "0061cb83-4195-4ab1-b25f-0646f2e1243d", Xg) \
    X(NaGuSt, "Nasal Guitar Stereo [XG]", "6fead491-5380-49ce-913b-070f795e7435", Xg) \
    X(HaMiGu, "Hammer Middle Guitar [XG]", "b4389479-9d1f-49d8-b309-d17f920519ab", Xg) \
    X(HaBrGu, "Hammer Bridge Guitar [XG]", "5499e8b4-564c-4dd7-9456-6665b4061a3f", Xg) \
    X(HaDoGu, "Hammer Double Guitar [XG]", "924cf500-ff5c-482f-aa48-81a52ee51db9", Xg) \
    X(HaStGu, "Hammer Stereo Guitar [XG]", "5df101e4-436e-4980-a4db-4a5633714a28", Xg) \
    X(FMChGu, "FM Chorus Guitar [XG]", "50035150-0645-4bb7-9cca-b04a4fe030a8", Xg) \
    X(FMChGS, "FM Chorus Guitar Soft [XG]", "6967d12a-cb9e-4632-8d05-a8d5a0932b21", Xg) \
    X(PesGui, "Pesky Guitar [XG]", "f2f0d2ce-dd14-4634-9181-77aef6fe1e7b", Xg) \
    X(ClaGui, "Clavi Guitar [XG]", "8d63bce9-ea85-41a1-8009-062400ce240b", Xg) \
    X(FunGu1, "Funk Guitar 1 [XG]", "df4dde24-6317-4887-84a9-74822c7988e8", Xg) \
    X(MuStGu, "Muted Steel Guitar [XG]", "1c435ff9-cf1e-4650-9284-381d3d91b5f2", Xg) \
    X(FuG2Xg, "Funk Guitar 2 [XG]", "4516b70c-b0ab-4d6f-9044-ef8033b5d34a", Xg) \
    X(JaMaGu, "Jazz Man Guitar [XG]", "baf05dd7-ccb0-4b7a-8100-20c76f17ed37", Xg) \
    X(WreGui, "Wrench Guitar [XG]", "ef421473-f442-4f28-89f9-abc21661af95", Xg) \
    X(WrHeGu, "Wrench Heavy Guitar [XG]", "33e3898d-1736-4eb1-b541-51c207b600b0", Xg) \
    X(WrDoGu, "Wrench Double Guitar [XG]", "70b8d015-0ada-456a-9aa9-d154a617f568", Xg) \
    X(TinGui, "Tin Guitar [XG]", "4c302f81-fb6f-4b46-81db-5043d373dd5c", Xg) \
    X(GrMuGu, "Groovey Muted Guitar [XG]", "c7c39ef1-5829-4c3b-90f8-6d662bd8690f", Xg) \
    X(MuDGXg, "Muted Distortion Guitar [XG]", "6811ebfd-c9c5-42f0-bea5-5b3723fd9c09", Xg) \
    X(OvGuDe, "Overdriven Guitar Detuned [XG]", "f2370a4d-c84a-4de4-8369-c1534b9505a7", Xg) \
    X(ParGui, "Parallel Guitar [XG]", "7a0608ee-7724-4367-a0ab-b234695f7162", Xg) \
    X(GuPiXg, "Guitar Pinch [XG]", "c175932d-7bbc-4d88-b32d-092613271a7d", Xg) \
    X(MaMiGu, "Manhattan Middle Guitar [XG]", "70e52ec1-3144-4a21-9dec-a694a46d42b6", Xg) \
    X(MaBrGu, "Manhattan Bridge Guitar [XG]", "26cdd21c-5d00-4679-953a-dd0a0b660e41", Xg) \
    X(MaDeGu, "Manhattan Detuned Guitar [XG]", "ea5cc9e8-11ba-42a7-87fa-0102d5559d97", Xg) \
    X(MaPoGu, "Manhattan Powered Guitar [XG]", "059d048e-fb45-42ff-b554-dd25e5385348", Xg) \
    X(DiRGXg, "Distorted Rhythm Guitar [XG]", "2166724d-570c-44a6-9bbd-034c08122073", Xg) \
    X(DiG2Xg, "Distortion Guitar 2 [XG]", "2e376186-09d7-414a-a538-738866ff442e", Xg) \
    X(DisGu3, "Distortion Guitar 3 [XG]", "415064e7-15ef-4dc0-a1fe-54c214821de3", Xg) \
    X(PoG2Xg, "Power Guitar 2 [XG]", "a942c6e0-c0cc-4f39-a6fb-5e672a25c51c", Xg) \
    X(PowGu1, "Power Guitar 1 [XG]", "6920630e-1bfa-4ef4-bb7c-255a55d5be63", Xg) \
    X(DiFiGu, "Distorted Fifths Guitar [XG]", "e2b54356-e64f-47f9-a858-9e6aadbbe90a", Xg) \
    X(FeGuXg, "Feedback Guitar [XG]", "c188060f-dec8-49cf-ab53-7c6dbc414900", Xg) \
    X(FeG2Xg, "Feedback Guitar 2 [XG]", "406330f8-55db-45f8-81a3-f00e87130363", Xg) \
    X(TwDiGu, "Twin Distortion Guitar [XG]", "baba64bd-8b04-4597-a8c5-dfe1e4f36dae", Xg) \
    X(RRG2Xg, "Rock Rhythm Guitar 2 [XG]", "3366d844-5a8e-4837-8c9a-ada2f48dfe26", Xg) \
    X(RoRhG1, "Rock Rhythm Guitar 1 [XG]", "a690884f-611a-4f2c-a489-b59eed8a5688", Xg) \
    X(BitGui, "Bite Guitar [XG]", "ec7c8ee3-c3ce-4bc4-9048-ade5989237c4", Xg) \
    X(BiReGu, "Bite Resonant Guitar [XG]", "7a44cd06-46df-47ba-afc2-c57eedbba896", Xg) \
    X(BiDeGu, "Bite Detuned Guitar [XG]", "39b0804a-3a47-4b1a-bbab-61c6d195d2e6", Xg) \
    X(BiPlGu, "Bite Plus Guitar [XG]", "b8750b3b-1558-4e93-b7ac-7da3ed93943b", Xg) \
    X(BurGui, "Burnout Guitar [XG]", "ab523db2-9358-4092-a7a3-ca8b0193400e", Xg) \
    X(BomGui, "Bombay Guitar [XG]", "3e7aaecd-8e39-4736-9a5f-b8cbde727bfa", Xg) \
    X(BoSuGu, "Bombay Sustained Guitar [XG]", "9fc71a68-8f0c-49f2-84c4-ba98328695f6", Xg) \
    X(Jaipur, "Jaipur [XG]", "e46faa2c-f090-43fe-bd99-a2ccb573d2b5", Xg) \
    X(AcoHar, "Acoustic Harmonics [XG]", "e25a9a0b-991d-4421-898f-bcbe30e25151", Xg) \
    X(GuFeXg, "Guitar Feedback [XG]", "b1d667e5-ca58-435f-ae65-114d35e71ade", Xg) \
    X(GuiHa2, "Guitar Harmonics 2 [XG]", "a3a49b01-1fa4-4d36-9275-243ea28f5ebb", Xg) \
    X(Shimla, "Shimla [XG]", "8c512198-3581-4591-8fbc-6648f1e77fda", Xg) \
    X(JazRhy, "Jazz Rhythm [XG]", "de0ef1b1-db3b-4e5f-950f-977338886c65", Xg) \
    X(PiAcBa, "Pick Acoustic Bass [XG]", "6dd59ce9-c518-4a6a-9ef1-1b1b10113fa4", Xg) \
    X(BlinBa, "Blink Bass [XG]", "a012a386-dbe0-4880-a135-753f59cf9edd", Xg) \
    X(VeCrUB, "Velocity Crossfade Upright Bass [XG]", "6d77f664-b96f-4173-8209-5e202808352d", Xg) \
    X(BosBas, "Boston Bass [XG]", "ed62b8c1-aad5-4328-9765-e159abe65a9c", Xg) \
    X(BoBrBa, "Boston Bright Bass [XG]", "61969b8a-9e3c-470b-93c0-4ebd2bd966c8", Xg) \
    X(CooBas, "Coolth Bass [XG]", "8b4ac341-2d5f-4c87-8e13-02915c15f35c", Xg) \
    X(CoBrBa, "Coolth Bright Bass [XG]", "8958bbcc-5744-4b11-b27a-c99ae8307189", Xg) \
    X(WaSyBa, "Walking Synth Bass [XG]", "edd282b1-5b87-4a96-819a-45390c97a23b", Xg) \
    X(DiCoBa, "Dim & Cool Bass [XG]", "10b9997a-e14e-4079-adfb-6e00443d1692", Xg) \
    X(FiDaBa, "Finger Dark Bass [XG]", "5eefb769-ea7b-4724-8ef6-1f18c70876b7", Xg) \
    X(FlaBas, "Flange Bass [XG]", "81c7e816-67bc-44ba-a728-b5206e453cbb", Xg) \
    X(FiBaDe, "Finger Bass Detuned [XG]", "f3d57d2a-96b1-4d4a-b958-f214c706f796", Xg) \
    X(BaDiEG, "Bass & Distorted Electric Guitar [XG]", "9bac5186-3ca8-4d48-9c96-e49dbe807cae", Xg) \
    X(FiSBXg, "Finger Slap Bass [XG]", "ba5d2368-f12c-4cb8-9dc4-cec4e774a022", Xg) \
    X(FiBas2, "Finger Bass 2 [XG]", "82764f61-4309-4e82-9cfa-ea38d518d465", Xg) \
    X(JazzBa, "Jazzy Bass [XG]", "96d21578-eaba-427c-8e9e-573255d398bf", Xg) \
    X(ModuBa, "Modulated Bass [XG]", "360596a5-6a33-4763-809d-227f2786ec8f", Xg) \
    X(ChaBas, "Chase Bass [XG]", "0b3a01b4-bc5e-4fd4-883a-748c6ff75408", Xg) \
    X(ChReBa, "Chase Resonant Bass [XG]", "90c118cc-cfde-4259-bf54-b085b0193f8c", Xg) \
    X(BluBas, "Blue Bass [XG]", "beec4763-842f-4f3e-a499-8c3ef9f65739", Xg) \
    X(JaBas2, "Jazzy Bass 2 [XG]", "9e7f7647-2dea-4c44-b5c3-4863997bfe78", Xg) \
    X(PiBas2, "Pick Bass 2 [XG]", "af9fc033-2c56-40fb-9a7c-7eeaaf829411", Xg) \
    X(MuPBXg, "Muted Pick Bass [XG]", "9cbef23b-5577-43bf-8484-14242c8fc433", Xg) \
    X(PiBaMG, "Pick Bass & Muted Guitar [XG]", "141e4a28-b677-4010-8be2-3943ff917e79", Xg) \
    X(HaPiBa, "Hard Pick Bass [XG]", "265ea2c3-de48-4d37-9abb-efe7c37e9b8d", Xg) \
    X(HaPiRB, "Hard Pick Resonant Bass [XG]", "cc03cc3d-301c-4f82-b64c-4f21c118f99c", Xg) \
    X(PiBaPl, "Pick Bass Plus [XG]", "f0187cc1-dcb5-477a-998f-11ffda635a77", Xg) \
    X(PiBas4, "Pick Bass 4 [XG]", "670f7ba2-5519-4127-afff-2e0273ae2aee", Xg) \
    X(FrB2Xg, "Fretless Bass 2 [XG]", "0d8294ed-2cde-4d92-99fa-8591d9949e47", Xg) \
    X(FrB3Xg, "Fretless Bass 3 [XG]", "c7fbda9f-23b1-42cb-937d-8a92c6bd6cf2", Xg) \
    X(FrB4Xg, "Fretless Bass 4 [XG]", "e7bb1ba1-b5e6-4db4-9b7b-acb108288b29", Xg) \
    X(PoFrBa, "Powered Fretless Bass [XG]", "f3e3a72a-382d-4012-b521-60c741259ece", Xg) \
    X(PoFrRB, "Powered Fretless Resonant Bass [XG]", "81884bbe-356a-4cde-9b4c-72dc34c30c7d", Xg) \
    X(TalBas, "Talking Bass [XG]", "1ff1dce0-a2df-4c78-b41e-d82d2d82f759", Xg) \
    X(NoFrBa, "Noisy Fretless Bass [XG]", "5b24263e-5f1a-4168-8e36-1d0775eaabd8", Xg) \
    X(SyFBXg, "Synth Fretless Bass [XG]", "023f59c4-83fe-4499-a587-6f5d4ecde344", Xg) \
    X(SmFrBa, "Smooth Fretless Bass [XG]", "2dee1af9-1a5a-4a6e-8e98-b52377541a21", Xg) \
    X(CosSla, "Cosmic Slap [XG]", "36a63767-dca2-42a4-ae60-ba7da3674b15", Xg) \
    X(ResSla, "Resonant Slap [XG]", "824eb8ae-20aa-45f1-8967-946458d732b0", Xg) \
    X(PuThBa, "Punch Thumb Bass [XG]", "37a8967a-092d-4927-bfd5-b51bac9a1583", Xg) \
    X(SlaBas, "Slapper Bass [XG]", "1886a0ed-9813-4900-b351-a771eb537033", Xg) \
    X(ThSlBa, "Thumb & Slap Bass [XG]", "eb811474-39f2-4531-8cde-b8b618f5d344", Xg) \
    X(GlSlBa, "Glitzy Slap Bass [XG]", "529952cd-fa27-44a5-a2a4-22168f33cc95", Xg) \
    X(FMSBXg, "FM Slap Bass [XG]", "fb5c0daa-ef37-4a48-bb4a-b550560fbabd", Xg) \
    X(FMSlDB, "FM Slap Detuned Bass [XG]", "6b7723c3-2b69-4171-b4cd-94acc7613879", Xg) \
    X(BrSlSB, "Bright Slap Split Bass [XG]", "b78e8eea-0264-4727-a5b6-38cab2fc2273", Xg) \
    X(WaSlBa, "Wah Slap Bass [XG]", "68083de1-1746-45c6-bf4c-335b74bea98c", Xg) \
    X(VeSwSB, "Velocity Switch Slap Bass [XG]", "cc79c1b1-b56b-4237-9e4b-7c0bfafdeb6e", Xg) \
    X(SyBa1D, "Synth Bass 1 Dark [XG]", "3f08ad0a-d203-446e-8cc4-445955530926", Xg) \
    X(FaReBa, "Fast Resonant Bass [XG]", "7bf04dac-c881-4a58-8390-0bd27cdedf8b", Xg) \
    X(TL66, "TL66 [XG]", "b4401701-245b-4d7e-8a96-9387b12b1379", Xg) \
    X(AcBaXg, "Acid Bass [XG]", "a53ca8a3-6d09-41c7-85d2-ead6414390f6", Xg) \
    X(ResBas, "Resonant Bass [XG]", "0b687936-d1fa-48c3-a405-1f3e9635b065", Xg) \
    X(MuPuBa, "Muted Pulse Bass [XG]", "a4fceec7-cb2a-4a25-82a5-281c9c230efb", Xg) \
    X(SloAtt, "Slow Attack [XG]", "14ae1e7e-e474-4a15-8ae4-b858a484b4e2", Xg) \
    X(ClBaXg, "Clavi Bass [XG]", "79a23ac3-1f7d-477c-a8ef-7aa3cfe1183f", Xg) \
    X(TeSyBa, "Techno Synth Bass [XG]", "1f84096e-589a-4792-8245-4193e0f057ed", Xg) \
    X(KicNBa, "Kick'n'Bass [XG]", "1da71a89-e1df-44a0-af98-eab0806a693f", Xg) \
    X(NEP, "NEP [XG]", "876b3fb2-ed37-4dab-a936-3bc9b970bf45", Xg) \
    X(Orbite, "Orbiter [XG]", "199a3bc5-9a29-4da6-aba6-d9dbc3e72862", Xg) \
    X(SqBaXg, "Square Bass [XG]", "cc8dd7a7-c7ac-4d23-a07d-396032bb72f5", Xg) \
    X(RubBas, "Rubber Bass [XG]", "c929a164-3f18-48f3-88d8-174fd8e85a4f", Xg) \
    X(Fish, "Fish [XG]", "b2f1ca04-37f2-428e-8f35-0151e5d6eae9", Xg) \
    X(HarRes, "Hard Resonance [XG]", "8fedb081-c5c4-4ba7-88bc-bbe02207391f", Xg) \
    X(WahSaw, "Wah Saw [XG]", "b52d70a8-f65e-4f3c-a2bd-1e05459491d7", Xg) \
    X(Pluto, "Pluto [XG]", "e56b784f-c3ae-47cc-a4f2-e6e42e945bd5", Xg) \
    X(PluPlu, "Pluto Plus [XG]", "4f47f8ea-f07c-448f-bd91-fd4ceb08d358", Xg) \
    X(Stimul, "Stimuli [XG]", "f371d332-f031-428d-852a-aa4cff84ce87", Xg) \
    X(RunPul, "Running Pulse [XG]", "838fe316-78ce-48f3-aa0e-1b204a10bbdb", Xg) \
    X(TalPul, "Talking Pulse [XG]", "37b9cc81-53ae-4d27-aeec-87908380507c", Xg) \
    X(Node, "Node [XG]", "2170708a-8e53-4107-b331-f65622d2925e", Xg) \
    X(Staine, "Stainer [XG]", "3d32e948-01f4-4632-9fc3-c3bc65d9f9b5", Xg) \
    X(StaAtt, "Stainer Attack [XG]", "a9c73669-c519-4cf7-8927-2ab14fb29724", Xg) \
    X(SweSqu, "Sweep Square [XG]", "c1c1ab43-e6af-47fe-852f-60e5e86cbad6", Xg) \
    X(SwSqPl, "Sweep Square Plus [XG]", "48baba50-0a00-45c0-b6f2-75a8a8d1e32e", Xg) \
    X(Stinks, "Stinks [XG]", "905a2ad5-a4be-4fdc-a456-f08ebe691a75", Xg) \
    X(StiRes, "Stinks Resonant [XG]", "0478a265-038d-475b-8be9-11905af6ffa8", Xg) \
    X(ResSqu, "Resonant Square [XG]", "109648d8-c786-4f6f-b170-5e64d025a63b", Xg) \
    X(Dagger, "Dagger [XG]", "0c14dd4f-abf4-4136-bd22-015d7de743e0", Xg) \
    X(Zinc, "Zinc [XG]", "7dba4d58-9d76-405a-924a-66ccd78db62e", Xg) \
    X(Sweepw, "SweePWM [XG]", "d74e95fb-87bc-4995-8996-e4866326ef21", Xg) \
    X(SweSte, "SweePWM Stereo [XG]", "157ea0b6-9dbb-4297-a0e8-e9df37385b08", Xg) \
    X(SloWah, "Slow Wah [XG]", "7211a180-5607-4614-b541-f554e99a4a50", Xg) \
    X(Crook, "Crook [XG]", "d7f3f802-ffdd-44a5-a57a-4f80d9eb61e4", Xg) \
    X(FaFrBa, "Fast Fretless Bass [XG]", "d5164419-c094-4f0e-8e1c-63e1751681a9", Xg) \
    X(Rubb30, "Rubber30 [XG]", "8c757cd0-07be-4d43-a4db-daeb7d845cf4", Xg) \
    X(FaReB2, "Fast Resonant Bass 2 [XG]", "48aea6c9-48b4-462a-92f7-ef91c8405d28", Xg) \
    X(MinBas, "Minneapolis Bass [XG]", "bb6b1194-944e-4972-9d81-a3a90afea152", Xg) \
    X(MiaBas, "Miami Bass [XG]", "648a7ef8-3e4b-4a61-bc77-ad8b24f1e8c6", Xg) \
    X(ReTaBo, "Resonace Talking Box [XG]", "6520742e-7ce3-4bd7-8940-46d04e33acbd", Xg) \
    X(HammXg, "Hammer [XG]", "2cfeac58-579f-41b5-9f59-f6c76b8a0215", Xg) \
    X(MeSyBa, "Mellow Synth Bass [XG]", "b58b8f1a-9154-4ad8-8b91-de32d3415df1", Xg) \
    X(SequBa, "Sequenced Bass [XG]", "b553952b-ea66-4b43-9b18-3439a6f715c4", Xg) \
    X(ClSyBa, "Click Synth Bass [XG]", "10152839-e22f-4eb8-aa4b-04631708ff44", Xg) \
    X(SyBa2D, "Synth Bass 2 Dark [XG]", "a4ef05b2-1733-480f-a9ea-9e54c53c0f46", Xg) \
    X(Zealot, "Zealot [XG]", "52a4f8cf-defd-4a2c-979c-b7ab335a241a", Xg) \
    X(SmSyBa, "Smooth Synth Bass [XG]", "eeb599a1-71a6-4e4a-bd0f-f37fa4fa873b", Xg) \
    X(MoSyBa, "Modular Synth Bass [XG]", "7a1c7155-7460-490e-8417-593fe34f16e4", Xg) \
    X(DXBass, "DX Bass [XG]", "1c574cc8-1a10-493b-bf8d-549b1ea393ed", Xg) \
    X(DXBaBr, "DX Bass Bright [XG]", "0f66417f-acdc-47ba-ae17-7f6f4f7a10ff", Xg) \
    X(XWiBXg, "X Wire Bass [XG]", "017c25e6-6ed5-49b1-b58d-f061c3ccc89a", Xg) \
    X(AtPuXg, "Attack Pulse [XG]", "a1c761fe-5941-4af7-b2d9-6baab5357196", Xg) \
    X(CSLigh, "CS Light [XG]", "c20a25fa-2167-4d45-bfc6-31c188c84819", Xg) \
    X(MetBas, "Metal Bass [XG]", "2e46c55f-29b5-4486-8aec-5264f80b25d5", Xg) \
    X(FoOsBa, "Forced Oscillation Bass [XG]", "564f9dcf-1a38-46f8-8e99-090c3406b3f7", Xg) \
    X(Cubit, "Cubit [XG]", "d3d4c9d3-f30b-48ab-ba4a-f626c436a18d", Xg) \
    X(CubPlu, "Cubit Plus [XG]", "e5247857-93ff-4707-ab97-9915540f0881", Xg) \
    X(Keel, "Keel [XG]", "49047e14-6a4e-4c2f-8305-12699b5f801d", Xg) \
    X(KeePow, "Keel Powered [XG]", "92485990-2a2b-4ce2-ab8a-c19160156139", Xg) \
    X(PlaPul, "Plain Pulse [XG]", "05e21649-0ae1-4dfa-96f7-af3e2e41caa9", Xg) \
    X(PowPul, "Powered Pulse [XG]", "b866d97d-76a7-42b4-900a-dd5e28eba532", Xg) \
    X(PoPuBr, "Powered Pulse Bright [XG]", "a7f69bed-2c1e-4c0f-8b00-a2cd3298e14c", Xg) \
    X(PowSaw, "Powered Sawtooth [XG]", "fb9fde78-c8fd-4e7e-bff7-a03a25707d3a", Xg) \
    X(SmBaXg, "Smooth Bass [XG]", "4b82b071-6e2d-41ba-91aa-95e4edd69586", Xg) \
    X(SynAtt, "Synth Attack [XG]", "3c23ef61-4666-48f6-8f85-254d85a4661f", Xg) \
    X(SlViXg, "Slow Violin [XG]", "0cba3d9b-2eaa-4b07-ae51-f3674b42a718", Xg) \
    X(UniVio, "Unison Violin [XG]", "b58f348b-4db4-4758-8123-e36a87e4457b", Xg) \
    X(CadVio, "Cadenza Violin [XG]", "248f6a62-9660-4923-bb78-7aacfb63faaa", Xg) \
    X(CaDaVi, "Cadenza Dark Violin [XG]", "26132b31-bbf4-424b-850e-5b077c4a4c60", Xg) \
    X(VioSec, "Violin Section [XG]", "c1300a79-a97f-45c1-a6ed-bbaabedd7ea4", Xg) \
    X(HaAtVS, "Hard Attack Violin Section [XG]", "166961a3-40db-4067-b226-4b435f2d25e0", Xg) \
    X(SlAtVS, "Slow Attack Violin Section [XG]", "cb29d9bb-4bd2-4482-b0cb-1d9f054cf81e", Xg) \
    X(VioDou, "Viola Double [XG]", "574a1bed-a545-4443-86f5-5fe9f2638da3", Xg) \
    X(SonVio, "Sonata Viola [XG]", "d72b8a33-63ae-4d2f-be5f-3383b63e45c6", Xg) \
    X(ViolSe, "Viola Section [XG]", "298ebb61-fd19-46cb-8275-3eb21212e5b4", Xg) \
    X(HaAViS, "Hard Attack Viola Section [XG]", "3544c2fc-5bbb-4fc2-9fdd-b43d874269ba", Xg) \
    X(SlAViS, "Slow Attack Viola Section [XG]", "97282f6a-0dab-46d1-adf2-23176b05e4d4", Xg) \
    X(CeSeXg, "Cello Section [XG]", "0946a502-00d8-4d7b-bbac-26990e159e6c", Xg) \
    X(HaAtCS, "Hard Attack Cello Section [XG]", "9ec686ae-9b44-4e05-9cd5-f3e39ab7b2bb", Xg) \
    X(SlAtCS, "Slow Attack Cello Section [XG]", "434c50d9-e747-4d9a-94c0-be3007470579", Xg) \
    X(CoSeXg, "Contrabass Section [XG]", "dcbb4aad-e4eb-4153-8018-d4d24ea1c7a2", Xg) \
    X(HaACoS, "Hard Attack Contrabass Section [XG]", "6d0101e8-a344-469d-a427-cd968376cfa1", Xg) \
    X(SlACoS, "Slow Attack Contrabass Section [XG]", "487d3c2f-e46d-4a88-9d46-b3d1f00e3c12", Xg) \
    X(SlTSXg, "Slow Tremolo Strings [XG]", "5660c211-1998-4159-91dd-b5cc4e932a16", Xg) \
    X(SuStXg, "Suspense Strings [XG]", "b6e70929-428b-47eb-a45d-1270508e6b8e", Xg) \
    X(FeaStr, "Fear Strings [XG]", "80133d3c-52c6-4d58-b71e-967bc39858d5", Xg) \
    X(FeDeSt, "Fear Detuned Strings [XG]", "d858d84b-4149-4130-a507-8c1c56d5e9d0", Xg) \
    X(ApoStr, "Apocalypse Strings [XG]", "eecc3674-2be9-4af5-b504-11db988efd95", Xg) \
    X(BrTrSt, "Bright Tremolo Strings [XG]", "56944737-c59f-4d33-9a28-028f72106768", Xg) \
    X(PizOct, "Pizzicato Octave [XG]", "3ef10715-b102-4bbe-bf1b-3618e58eb204", Xg) \
    X(Sleep, "Sleep [XG]", "8adf7c46-9b5b-4640-8eb1-700a310c8e5b", Xg) \
    X(Colleg, "Collegno [XG]", "de07f509-3f6a-44cc-b9bc-623325a21427", Xg) \
    X(YaChXg, "Yang Chin [XG]", "66bff2a4-cde1-4b72-9122-90edc972abf1", Xg) \
    X(ElecHa, "Electric Harp [XG]", "1c7fdcfe-1c00-490a-874f-04065195aefc", Xg) \
    X(VioHar, "Violin Harp [XG]", "80ba5898-b5fb-4d48-a168-b1f429fa5ee8", Xg) \
    X(ViHaDe, "Violin Harp Detuned [XG]", "4a28b6ff-4208-41c4-908b-5e761d2ae0aa", Xg) \
    X(RolHit, "Roll & Hit [XG]", "d64153aa-61e9-4a61-8e4b-7a08bfbb64d4", Xg) \
    X(SteStr, "Stereo Strings [XG]", "2411a469-72b2-43e9-9bca-a8398bdf256b", Xg) \
    X(SloStr, "Slow Strings [XG]", "5c0a3277-20d1-47df-b3dd-6a8bab798a28", Xg) \
    X(SfoStr, "Sforzando Strings [XG]", "d43c492f-0a53-4d74-bc54-39a36cca7861", Xg) \
    X(ArcStr, "Arco Strings [XG]", "f8c868f3-fa4e-49b7-ad14-0f7076b2519e", Xg) \
    X(Str60s, "60's Strings [XG]", "4ac65c26-9b2a-4910-b171-c305a3d279fe", Xg) \
    X(OrcStr, "Orchestra Strings [XG]", "d8b49454-4501-41e0-b5a3-302534a56ff2", Xg) \
    X(OrcSt2, "Orchestra Strings 2 [XG]", "9779ca79-222b-47ab-8bfe-49e1518d04ad", Xg) \
    X(TrOrXg, "Tremolo Orchestra [XG]", "b6f07a8c-5c69-44e0-814c-b1eb85aaab37", Xg) \
    X(VeloSt, "Velocity Strings [XG]", "d8dd23a1-6794-48a1-98ac-6c87feaf58b5", Xg) \
    X(LenStr, "Lento Strings [XG]", "5ba04e6b-6081-4b03-998a-f05bbc626c3d", Xg) \
    X(SupStr, "Super Strings [XG]", "4258195d-8e21-4bdf-b9cb-2aa0d0babf9a", Xg) \
    X(SuStSt, "Super Strings Stereo [XG]", "f3dff571-5f00-44d7-91b7-6de0d6a2d584", Xg) \
    X(TriStr, "Triste Strings [XG]", "aa6c9d9f-956f-49ed-a378-f95f5ee2dfe5", Xg) \
    X(BasStr, "Basso Strings [XG]", "e9e8b342-a21b-41d5-832d-2dc545b3d01f", Xg) \
    X(StHiSt, "Staccato High Strings [XG]", "5204fbb8-0349-4c2a-b16c-4e80a037d073", Xg) \
    X(StLoSt, "Staccato Low Strings [XG]", "d27334b6-2f90-4fb5-add7-84481ecc8ef4", Xg) \
    X(HalStr, "Hall Strings [XG]", "05f2f2ea-4050-4234-be80-739d682aeeb7", Xg) \
    X(StFrHo, "Strings + French Horn [XG]", "6b3b3596-316c-4fe7-a856-a5b8d9796e05", Xg) \
    X(SolStr, "Solid Strings [XG]", "40e5ae27-96ec-4265-b56b-f47fc1f23c6c", Xg) \
    X(SweStr, "Swell Strings [XG]", "9ecc6b36-7ffa-4fcc-890b-1dba64e02540", Xg) \
    X(StBrSe, "Strings + Brass Section [XG]", "37cc39a4-78d7-4c19-84d6-78db691ecc01", Xg) \
    X(OctSt3, "3 Octave Strings [XG]", "bedf0bc3-74a1-4d6d-8af8-c50806c35f9b", Xg) \
    X(ParSt5, "5 Part Strings [XG]", "051b7c0c-2717-4bc1-8668-2f3a66fc2f6d", Xg) \
    X(StSlSt, "Stereo Slow Strings [XG]", "a6cc86c0-0739-42d2-a591-ff18bb5696e3", Xg) \
    X(LeStXg, "Legato Strings [XG]", "2f14457e-898c-4709-9d62-3798293fa419", Xg) \
    X(WaStXg, "Warm Strings [XG]", "07d7c732-821d-4f61-a8eb-d860c17a8e33", Xg) \
    X(KinStr, "Kingdom Strings [XG]", "b615c4d5-560a-4bb5-8c30-c81a8f37f04a", Xg) \
    X(Str70s, "70's Strings [XG]", "5f5798e8-c40f-46e3-a8bf-62a8e1a77614", Xg) \
    X(StrEn3, "String Ensemble 3 [XG]", "97223ebf-3c56-4f65-8746-26e09b389e0f", Xg) \
    X(Memory, "Memory [XG]", "cb6f4c03-27ef-41d4-83f5-b816843e5ed4", Xg) \
    X(Zephyr, "Zephyr [XG]", "2dd80c37-3216-490d-974c-59ef2255703f", Xg) \
    X(ResStr, "Resonant Strings [XG]", "1f794e17-8873-4445-b537-454bd32e3542", Xg) \
    X(SyS3Xg, "Synth Strings 3 [XG]", "91408688-6237-4a00-a816-0fe950cb4c73", Xg) \
    X(Monarc, "Monarchy [XG]", "6e41ff93-4684-418a-b688-ace240bc699d", Xg) \
    X(GraPad, "Grand Pad [XG]", "afd7e612-1637-4aa1-a15d-8a7d428ddef1", Xg) \
    X(SweeSt, "Sweep Strings [XG]", "86a4e3d2-b7e8-4250-9bc5-ec88958ccb73", Xg) \
    X(SwStOc, "Sweep Strings Octave [XG]", "cadad7b3-deb7-49cd-b726-d124d22a48c1", Xg) \
    X(SyS4Xg, "Synth Strings 4 [XG]", "c96a9e4f-0f2d-4deb-9c10-1925df707511", Xg) \
    X(SyS5Xg, "Synth Strings 5 [XG]", "72b50454-f74b-491f-a712-0d1ae83e9025", Xg) \
    X(Solitu, "Solitude [XG]", "3dcf237d-8067-4e18-acf6-44d9b1b49f5d", Xg) \
    X(Fate, "Fate [XG]", "e7896c03-5a36-49fd-bf55-47237396288d", Xg) \
    X(Thuliu, "Thulium [XG]", "9d36ccc8-6c9f-4616-96fd-4d05ca03407f", Xg) \
    X(Brook, "Brook [XG]", "28b8176f-45de-4c6f-b918-5db0170d2d52", Xg) \
    X(BroSte, "Brook Stereo [XG]", "7c66c649-dc7b-4e39-82f8-bacf7fb66acf", Xg) \
    X(OlSySt, "Old Syhth Strings [XG]", "a45119a3-f424-4be7-b121-30b4c9ca3208", Xg) \
    X(TraWin, "Trade Wind [XG]", "be584deb-62d5-4793-b00b-1d5d54a7f825", Xg) \
    X(WorHol, "Worm Hole [XG]", "4f68d834-2d94-4912-89cb-bd6e45376052", Xg) \
    X(Hope, "Hope [XG]", "5c5f80cd-c10f-471c-b167-2abd6ebdd334", Xg) \
    X(Virgo, "Virgo [XG]", "69a9581e-7484-4e5f-bb12-fbe37c1229d8", Xg) \
    X(Platin, "Platinum [XG]", "e16b3c47-2346-4142-81a1-1f3776d51462", Xg) \
    X(OctPWM, "Octave PWM [XG]", "cd1d7944-40fa-4c04-a74f-6a9ab7bc7d60", Xg) \
    X(Taurus, "Taurus [XG]", "1d7c5d84-7a23-4112-aa55-339ce4d87dc4", Xg) \
    X(Frost, "Frost [XG]", "5f274f04-29d0-46fb-8b6c-b11239c683e2", Xg) \
    X(Leo, "Leo [XG]", "346a6f58-8bb3-4534-9aa4-fdb5e49a1ca8", Xg) \
    X(SolPle, "Solar Plexus [XG]", "b4163177-c557-4974-be25-3dc74a8c8e8a", Xg) \
    X(SunRis, "Sun Rise [XG]", "b22d639e-5014-4f58-ac26-e47ba9b42976", Xg) \
    X(SteCho, "Stereo Choir [XG]", "dad88065-50ac-46b9-bf86-37b1f90a46ed", Xg) \
    X(ChAah2, "Choir Aahs 2 [XG]", "31aded83-5718-4736-bcc5-ac815e580ba5", Xg) \
    X(MellCh, "Mellow Choir [XG]", "0d772619-7ae8-43ab-8956-a3897beb0fd2", Xg) \
    X(Gasp, "Gasp [XG]", "636e666c-4c13-45d4-95cc-ce95a3a01598", Xg) \
    X(ChStXg, "Choir Strings [XG]", "b321ce0a-7786-45b9-9fac-1ea7a7815974", Xg) \
    X(DeaSea, "Dead Sea [XG]", "c04f97f3-278c-4eef-9a4e-543977da1697", Xg) \
    X(StChAa, "Strings & Choir Aahs [XG]", "44ff6ba2-30ea-43fa-a30f-4cb954043415", Xg) \
    X(MaChAa, "Male Choir Aahs [XG]", "4cd08bcd-4311-430e-bd54-78b7d0dacff7", Xg) \
    X(Scroll, "Scroll [XG]", "073dd626-b947-4f76-a895-b41d70f2c097", Xg) \
    X(ScrPlu, "Scroll Plus [XG]", "5cfe98a6-07db-46e0-989c-8aa5d944218d", Xg) \
    X(AahSte, "Aah Stereo [XG]", "1def49bb-8600-429b-af43-50037bc8f67c", Xg) \
    X(AahMix, "Aah Mix [XG]", "9b2eece6-0d5b-4cc9-9d24-67bb4e911349", Xg) \
    X(AaWiOr, "Aah with Orchestra [XG]", "0e1e484c-60b5-4549-8541-115b69627ad1", Xg) \
    X(VoiDoo, "Voice Doo [XG]", "2877e8f8-8c93-4a35-b74f-24a8a521ecf6", Xg) \
    X(Hmn, "Hmn [XG]", "bf202d9b-3e1d-4470-80a6-26088329dd2f", Xg) \
    X(WhiCho, "Whirl Choir [XG]", "878b9b4c-81ad-4d03-a55d-f8f3f7c70a4a", Xg) \
    X(OohSte, "Ooh Stereo [XG]", "27526aa8-9d92-46b3-8d24-c52caeaee02d", Xg) \
    X(VoiHum, "Voice Humming [XG]", "bfe83d61-5349-4fa1-bfc6-05816cf87bc4", Xg) \
    X(SyV2Xg, "Synth Voice 2 [XG]", "d1a0011d-6572-4b05-97a0-645761875448", Xg) \
    X(Choral, "Choral [XG]", "45aae114-a110-4933-8ecc-809a0ddc2708", Xg) \
    X(AnVoXg, "Analog Voice [XG]", "18b99ddf-e507-41b9-b87f-f67340716647", Xg) \
    X(Aspira, "Aspirate [XG]", "b4d3eea7-08e2-4cba-8cd9-b0eaa358dc17", Xg) \
    X(AspDet, "Aspirate Detuned [XG]", "78e326d8-a424-4a51-af12-3c49c6d5ddbd", Xg) \
    X(Facula, "Facula [XG]", "1bb09ead-eca0-4dd8-9336-31b269dee65c", Xg) \
    X(LoFiHi, "Lo-Fi Hit [XG]", "8e1a2cd3-3ccd-4eac-b21a-9cce166266a0", Xg) \
    X(OrcHi2, "Orchestra Hit 2 [XG]", "f94ae22a-3755-4576-a78e-986585e8d77b", Xg) \
    X(Throne, "Throne [XG]", "499d9b57-69c9-4d71-87f1-ff58cdf8f60c", Xg) \
    X(Impact, "Impact [XG]", "d8bd53bc-27d3-455f-9dd7-f4ecd14e5fb5", Xg) \
    X(BrasSt, "Brass Stab [XG]", "0660ea8a-7497-43f5-b51b-e124dda10618", Xg) \
    X(DoHiXg, "Double Hit [XG]", "5dd504c9-5e3c-4869-ab7c-63440b88ee25", Xg) \
    X(BrSt80, "Brass Stab 80 [XG]", "634e00f5-00e6-490d-b80b-88de57b8fc9c", Xg) \
    X(BaHiXg, "Bass Hit [XG]", "c3bece4e-7922-4423-b44d-98618988426f", Xg) \
    X(BaHPXg, "Bass Hit Plus [XG]", "7c2aaa01-8ba9-4b2a-9c4d-06a662ba9a9d", Xg) \
    X(Hi6tXg, "6th Hit [XG]", "e5aac4eb-4368-4ccb-be5b-ebe1166c75f5", Xg) \
    X(HiPl6t, "6th Hit Plus [XG]", "4144dc4a-22a9-4df1-aeb8-1708e046056e", Xg) \
    X(EuHiXg, "Euro Hit [XG]", "6145a91b-1a08-4665-b129-4dead6d3bfa5", Xg) \
    X(EuHiPl, "Euro Hit Plus [XG]", "1a871673-3a27-4479-9071-98d44d635b03", Xg) \
    X(Blowou, "Blowout [XG]", "7e11945d-6c00-4e5d-8a8c-fc54365a02d0", Xg) \
    X(Tricer, "Triceratops [XG]", "6dd17f66-543f-4082-80cf-538a6da3b5cf", Xg) \
    X(Tru2Xg, "Trumpet 2 [XG]", "39686d23-3a19-4c15-8cf0-459deedafc5a", Xg) \
    X(BrTrXg, "Bright Trumpet [XG]", "12027653-3e7c-4a18-a43e-72f07f0f674b", Xg) \
    X(WaTrXg, "Warm Trumpet [XG]", "8b6a4fbc-1a95-4079-9045-b2524b8a2a34", Xg) \
    X(DaTrXg, "Dark Trumpet [XG]", "82e82ec1-15e5-417f-94b7-654d4298aa28", Xg) \
    X(DaTSXg, "Dark Trumpet Soft [XG]", "a4691579-cbb0-449b-9b1b-98e286244670", Xg) \
    X(SofTru, "Soft Trumpet [XG]", "f2a1529f-220b-4dcd-b7b9-2d3426f07f34", Xg) \
    X(Blow, "Blow [XG]", "1bcf096a-bd2c-4fe9-8b38-f1012b54f236", Xg) \
    X(BloDou, "Blow Double [XG]", "7184e592-1e33-4dcc-ba95-151b442e43f2", Xg) \
    X(Trum4t, "4th Trumpet [XG]", "f4f08a31-e2ba-4675-8b06-0251357e36ef", Xg) \
    X(SyTrXg, "Synth Trumpet [XG]", "1feaa5cd-5b88-4c42-a7e0-c7671690dbd3", Xg) \
    X(SweTru, "Sweet Trumpet [XG]", "88de9a34-67e3-4cd2-bcd1-726b0eb7bae7", Xg) \
    X(MeSwTr, "Mewllow Sweet Trumpet [XG]", "5e868ce9-16bd-4276-bb5a-4f8ee270623c", Xg) \
    X(NorTru, "Normal Trumpets [XG]", "6b789652-b644-4a50-8594-266258781fca", Xg) \
    X(BriTru, "Brilliant Trumpet [XG]", "2f260dbb-010e-4823-b978-b34639cf077b", Xg) \
    X(Fanfar, "Fanfare [XG]", "93dc4dd2-c6d7-4565-ab99-d251aa97a1a3", Xg) \
    X(FlHoXg, "Flugel Horn [XG]", "e4d157c7-890d-462d-aa21-9e7280ca881b", Xg) \
    X(Cornet, "Cornet [XG]", "a5fc74ca-e361-4da6-976f-e203f5e21e9d", Xg) \
    X(Tro2Xg, "Trombone 2 [XG]", "4bccde0c-5653-4475-8665-90490d7532d2", Xg) \
    X(BriTXg, "Bright Trombone [XG]", "b924dc80-9a67-4807-9aee-3db4c0a3e554", Xg) \
    X(MelTro, "Mellow Trombone [XG]", "62d6be36-e6f1-421e-879f-94d013b837fc", Xg) \
    X(JJJ, "JJJ [XG]", "06ee3ec7-f717-4b3f-8d02-0cfbbecf951b", Xg) \
    X(BriTro, "Brilliant Trombone [XG]", "e6190b1a-74ee-46d3-a342-d481960528b7", Xg) \
    X(HaAtTr, "Hard Attack Trombone [XG]", "146e1c41-e98b-4131-b84d-152002602247", Xg) \
    X(BrBaTr, "Bright Bass Trombone [XG]", "44b88bbc-7048-4804-a513-e41c2cfb8ad8", Xg) \
    X(HaAtBT, "Hard Attack Bass Trombone [XG]", "f63d5e28-0154-4c30-bc90-0dc95db227e0", Xg) \
    X(Tub2Xg, "Tuba 2 [XG]", "d5b1bb47-7352-43a4-b6d4-a12d48d57ad0", Xg) \
    X(HaAtTu, "Hard Attack Tuba [XG]", "3b58a3aa-2f66-4ed2-8f44-71b6441b9b41", Xg) \
    X(SlAtTu, "Slow Attack Tuba [XG]", "1ec6b4d9-85c7-4360-9c09-2086f3e605a8", Xg) \
    X(EuphXg, "Euphonium [XG]", "d5141395-c78a-4f5c-b1ce-be561d75f5ec", Xg) \
    X(Backya, "Backyard [XG]", "6faa55ae-7e5a-4730-bf34-dc6c1ffe426e", Xg) \
    X(MuT2Xg, "Muted Trumpet 2 [XG]", "621a884a-c20d-4ded-96a6-38a7c3ef7fdf", Xg) \
    X(Backst, "Backstairs [XG]", "890b1df9-667a-485d-9c43-60eb3847153f", Xg) \
    X(FrHoSo, "French Horn Solo [XG]", "3a00e1d6-648a-441a-94fd-aade85b05dc7", Xg) \
    X(FrH2Xg, "French Horn 2 [XG]", "97bbec49-f2ae-4be1-b76d-a063c73cb3dd", Xg) \
    X(HornOr, "Horn Orchestra [XG]", "8bca94f6-3ff9-4ade-9d2f-abd0a793e44b", Xg) \
    X(SyHoXg, "Synth Horn [XG]", "16c2764e-14d1-455e-9a3b-ae2160c7ae1c", Xg) \
    X(HorOr2, "Horn Orchestra 2 [XG]", "a8058d8f-f1dd-4212-b522-76470e3df70d", Xg) \
    X(BrFrHo, "Bright French Horn [XG]", "37840e0f-9171-4617-91f7-cffc08d6ea90", Xg) \
    X(HaAtFH, "Hard Attack French Horn [XG]", "3ee478c2-6cc7-4bc7-9ed7-afaeffae19ab", Xg) \
    X(SteBrS, "Stereo Brass Section [XG]", "8399774c-884f-4806-b4a6-3b7fe1b93f20", Xg) \
    X(SfoBra, "Sforzando Brass [XG]", "f472d46b-d85a-49ee-ad17-f186ff62f521", Xg) \
    X(MilBra, "Mild Brass [XG]", "86d7fb40-405e-4f66-9fcf-03d51969ba2a", Xg) \
    X(TrTrSe, "Trumpet & Trombone Section [XG]", "55540ab3-bc1b-44ec-9c13-7ec6718bb5d0", Xg) \
    X(TrTrS2, "Trumpet & Trombone Section 2 [XG]", "9d4344da-f1b6-4b38-9192-f1f35df04753", Xg) \
    X(BrFaXg, "Brass Fall [XG]", "2ac4f48c-93a4-44e9-b2cc-d67c5be73584", Xg) \
    X(BraSe2, "Brass Section 2 [XG]", "a257531e-b73d-421a-adc5-25cc064f9c6b", Xg) \
    X(HigBra, "High Brass [XG]", "8290500e-2f71-4f22-9627-83a79a9cc1e1", Xg) \
    X(MelBra, "Mellow Brass [XG]", "1abc093d-273d-4ec6-b405-3ac0e5083361", Xg) \
    X(Bund, "Bund [XG]", "72588dc2-fbf8-435c-9714-aefd0317b971", Xg) \
    X(FakHor, "Fake Horns [XG]", "b52a9d0f-e445-462a-944a-d3a877ce39ba", Xg) \
    X(FaHoOc, "Fake Horns Octave [XG]", "6f748aec-c47c-4587-80e0-ac915e072459", Xg) \
    X(SupBra, "Super Brass [XG]", "b3e1974c-96bc-4c50-b931-ca25dffb68df", Xg) \
    X(SuBrCu, "Super Brass Cut [XG]", "a3834933-3a28-4500-818f-e0d18e160df4", Xg) \
    X(SuBrBl, "Super Brass Blown [XG]", "92a001c2-6aaa-48ce-a5ea-26575a82af1b", Xg) \
    X(PowSfo, "Powered Sforzando [XG]", "58d5e36a-641f-4df8-b0f4-b1283ccec310", Xg) \
    X(PoSfBr, "Powered Sforzando Bright [XG]", "8426dbb3-ed1c-4b94-9d7f-e333ee334674", Xg) \
    X(AltTru, "Alto & Trumpet [XG]", "f635f316-86c9-4487-953e-5d154bd6147d", Xg) \
    X(TenTru, "Tenor & Trumpet [XG]", "cab6d31a-8fc2-4e19-adff-d1fdcd78bfde", Xg) \
    X(BraBro, "Brass Brothers [XG]", "38a7a345-4759-4927-9d6f-8120f138b03b", Xg) \
    X(VagBro, "Vague Brothers [XG]", "e81f0bb0-4efc-4563-baa4-b565ee8491a4", Xg) \
    X(BraSe3, "Brass Section 3 [XG]", "6e0ef1a4-2404-494a-856c-2892b840f608", Xg) \
    X(SfoBr2, "Sforzando Brass 2 [XG]", "661673c4-7742-47a8-b697-94b17ad0b990", Xg) \
    X(OcBrXg, "Octave Brass [XG]", "9226211b-4b61-4556-9bd1-27a62805e658", Xg) \
    X(Alps, "Alps [XG]", "b6d999c1-bc84-491f-8752-76ce664d1532", Xg) \
    X(SyBrEn, "Symphonic Brass Ensemble [XG]", "e2e71311-82e3-425a-9643-19151b00c19c", Xg) \
    X(Phoeni, "Phoenix [XG]", "467bcfc9-833b-4dcc-a9d4-e64afdaa1090", Xg) \
    X(QuaBra, "Quack Brass [XG]", "482cf919-5534-4a08-a788-1f00bc06ae5a", Xg) \
    X(ReSyBr, "Resonant Synth Brass [XG]", "a9280970-78c6-44ec-9418-613c946d790a", Xg) \
    X(SyB3Xg, "Synth Brass 3 [XG]", "342f5be4-8e17-4c93-9914-364425c890bc", Xg) \
    X(AnaSfo, "Analog Sforzando [XG]", "716514f6-bfe7-4d8d-b10c-34df7459a121", Xg) \
    X(JuBrXg, "Jump Brass [XG]", "b76cc723-d29b-4371-8af5-2d52d44952d6", Xg) \
    X(SyBrSO, "Synth Brass with Sub Oscillator [XG]", "6183843c-12fc-4b80-9083-3e5e899a294c", Xg) \
    X(AnVeB1, "Analog Velocity Brass 1 [XG]", "6f360c69-8959-42b3-acb1-47ad75636351", Xg) \
    X(AnaBr1, "Analog Brass 1 [XG]", "54e73cde-7b4b-4827-b0e4-43a4c31747ab", Xg) \
    X(SynThe, "Synth Then [XG]", "faa10e15-81d1-4ca2-a73e-04d3978f70ab", Xg) \
    X(SyBrXg, "Sync Brass [XG]", "2e3bd4f3-e211-4a1a-aa9f-d10c5ed8a49b", Xg) \
    X(SyBrSt, "Sync Brass Stereo [XG]", "cdb0ae66-1bd5-4d45-8339-ab175c47ed27", Xg) \
    X(AnaHo1, "Analog Horns 1 [XG]", "2277a2a4-1ac0-4984-bb24-7f6a710a0605", Xg) \
    X(AnaHo2, "Analog Horns 2 [XG]", "7a75fa6c-3bee-4abb-95c8-88df0ccb588c", Xg) \
    X(AnHoOc, "Analog Horns Octave [XG]", "ba832536-939c-4e16-90c0-327afb74e6eb", Xg) \
    X(SaBrPo, "Sawtooth Brass Powered [XG]", "1943cd53-3e82-4663-b58b-69ac5feb2f71", Xg) \
    X(SoBrXg, "Soft Brass [XG]", "e4d287c2-e01b-4a61-89f3-b75a1daafe2c", Xg) \
    X(PolBra, "Poly Brass [XG]", "d7d4d144-8fd4-4b64-8d04-e75e74ae8b22", Xg) \
    X(SyB4Xg, "Synth Brass 4 [XG]", "622c81dd-35d9-4896-9fa4-d6930b1cbf31", Xg) \
    X(ChoBra, "Choir Brass [XG]", "e9e42fba-10d7-4326-9e25-61d2c7920566", Xg) \
    X(AnHoRi, "Analog Horns Rich [XG]", "d981d688-41fa-4a99-abdd-443e543367bc", Xg) \
    X(AnVeB2, "Analog Velocity Brass 2 [XG]", "d850a387-8812-442f-b98d-a0d6b5446c37", Xg) \
    X(AnaBr2, "Analog Brass 2 [XG]", "b3d0a676-b3f0-45c5-810c-03688ed3684b", Xg) \
    X(SofCut, "Soft Cut [XG]", "f20f25f5-febe-4701-99aa-d63a8749c3d7", Xg) \
    X(AnHoSo, "Analog Horns Soft [XG]", "ee3da3ce-d14d-407b-8489-8e7acae83e16", Xg) \
    X(VaSoSa, "Vague Soprano Sax [XG]", "d828aad0-4fbe-4893-8795-059e6529e489", Xg) \
    X(Medita, "Meditation [XG]", "cc8f0661-122a-4414-942e-948498301cf9", Xg) \
    X(MedRes, "Meditation Resonant [XG]", "0a766565-c04d-4109-8bdf-32438a6d62b9", Xg) \
    X(AlSaLe, "Alto Sax Legato [XG]", "8f4ecd72-ec26-4389-93ac-3759a300b692", Xg) \
    X(SaSeXg, "Sax Section [XG]", "05800080-6dae-4887-9ab3-1f893cab9d6c", Xg) \
    X(HyAlSa, "Hyper Alto Sax [XG]", "7b40e7e8-7d8e-49af-bb85-c4c0987cc3a2", Xg) \
    X(AlSaPo, "Alto Sax Powered [XG]", "50ec72d1-be6f-4338-a7c6-79def7b56084", Xg) \
    X(FakAlt, "Fake Alto [XG]", "6e2e0962-9662-448d-849c-96d70a96d345", Xg) \
    X(FaAlPl, "Fake Alto Plus [XG]", "3fd518ad-9ecb-4bd5-801d-9347298cd43a", Xg) \
    X(FaAlDe, "Fake Alto Detuned [XG]", "60d0003b-a5db-413e-bb3d-f9a2b6cf5c9a", Xg) \
    X(BrTSXg, "Breathy Tenor Sax [XG]", "e749666f-9248-4736-a95f-be89ff7e1e0f", Xg) \
    X(SoTeSa, "Soft Tenor Sax [XG]", "9f60c6c7-4f3f-451f-a670-6a4949eeb305", Xg) \
    X(TenSa2, "Tenor Sax 2 [XG]", "4923709c-92d3-4946-b23c-552ba10d6aa7", Xg) \
    X(SupTen, "Super Tenor [XG]", "4b9baacf-b798-4ab4-99f3-7bc1ea64b0ef", Xg) \
    X(SuTePl, "Super Tenor Plus [XG]", "dde72b29-a961-4062-b47d-11425f60e90b", Xg) \
    X(SuTeSt, "Super Tenor Stereo [XG]", "02355d1b-1d3f-4410-a74c-d1a595a121cc", Xg) \
    X(TenAlt, "Tenor & Alto [XG]", "9b88660b-9d4f-436e-b18b-37cab898a4f2", Xg) \
    X(Heinz, "Heinz [XG]", "e483fcea-4d5f-4f49-a80a-e252d369e890", Xg) \
    X(HeiUni, "Heinz Unison [XG]", "626106eb-4425-4350-bd69-5fb61133e29d", Xg) \
    X(ObExXg, "Oboe Expressive [XG]", "9ae58d19-eb22-432b-a22f-a0ca44e6d343", Xg) \
    X(SyntCl, "Synth & Clarinet [XG]", "1630683c-e348-47bb-93a6-3dac545208ce", Xg) \
    X(BasCla, "Bass Clarinet [XG]", "c6178d41-8cf0-438b-a8c9-bde6964859ec", Xg) \
    X(BangDi, "Bang Di [XG]", "a726ccbd-d975-4cf3-95a8-7eb8ba545d1f", Xg) \
    X(NeaBre, "Neat Breath [XG]", "9e02f0e4-7ebf-4273-a54d-161877e2ea16", Xg) \
    X(Boehm, "Boehm [XG]", "4ee65432-21ad-49f2-b67e-b5a7042657bc", Xg) \
    X(BoeBre, "Boehm Breathy [XG]", "3c8b6ca7-0cc7-427f-a02b-74e8cc6afec7", Xg) \
    X(Pastor, "Pastorale [XG]", "d02f832d-359d-4369-b6ba-f18f4f4c5b1d", Xg) \
    X(Shephe, "Shepherd [XG]", "67c0f547-da05-4046-a313-8474b8a229d4", Xg) \
    X(QuDi, "Qu Di [XG]", "d5d7d63c-d6ce-494c-946a-d3eff05c0b07", Xg) \
    X(Piplit, "Piplith [XG]", "1782dccb-c11d-4b8e-9f3d-3f8358d45aae", Xg) \
    X(Home, "Home [XG]", "fbdd6146-9f15-4bf7-b177-db28d25c8908", Xg) \
    X(PanFl2, "Pan Flute 2 [XG]", "46cada5f-f30b-4303-b6ad-281b5830b00f", Xg) \
    X(Meadow, "Meadow [XG]", "09d0dfd0-6143-407d-b72f-868466fb1c9b", Xg) \
    X(KawaXg, "Kawala [XG]", "062e54b5-8412-4388-84de-bf7f3fb6bb32", Xg) \
    X(BotLeg, "Bottle Legato [XG]", "ad7ba3ca-a2a7-4fe3-a9b5-fee97e1612df", Xg) \
    X(Reveri, "Reverie [XG]", "8e2e0135-95d7-454e-9014-61599251a526", Xg) \
    X(Opalin, "Opalina [XG]", "65f2d0da-268c-429c-bf98-2d509c631829", Xg) \
    X(SquLe2, "Square Lead 2 [XG]", "4755bcef-1c38-4be5-8ab5-ffd6a71c8c7a", Xg) \
    X(LMSqXg, "LM Square [XG]", "c2b29ef6-eea1-439a-bd8a-6f774e178072", Xg) \
    X(Hollow, "Hollow [XG]", "03e20d11-d966-4227-9da1-6507356be326", Xg) \
    X(Shroud, "Shroud [XG]", "2921e24e-34e5-4467-8dc8-c4ee0ad71f13", Xg) \
    X(Oscil2, "2 Oscillators [XG]", "f0d5f9ac-7886-47a0-8381-930410d853ca", Xg) \
    X(Mellow, "Mellow [XG]", "c3191096-2927-47f8-b467-898b7dc7da00", Xg) \
    X(SolSin, "Solo Sine [XG]", "235b5c2e-5641-4a88-8c10-adbf0c7ce860", Xg) \
    X(SiLeXg, "Sine Lead [XG]", "bf13b20f-c4b3-4ede-be80-b76eb82c5e85", Xg) \
    X(PuLeXg, "Pulse Lead [XG]", "dff6c518-08c9-41a1-8e1d-dfa115f4baee", Xg) \
    X(SynLea, "Sync Lead [XG]", "b7b24faf-1a83-4f18-9de9-9e7ab855d722", Xg) \
    X(ForOsc, "Forced Oscillation [XG]", "c37f7659-042c-4720-8845-b9f474187727", Xg) \
    X(Accent, "Accent [XG]", "e0b22995-19e6-4d4c-a864-61330d2bc1e1", Xg) \
    X(Brick, "Brick [XG]", "35de7ff6-b3d6-4cb0-aa08-fef51aba295a", Xg) \
    X(Alum, "Alum [XG]", "065b5d50-dac8-4e95-bd36-89e4a2a9c4a4", Xg) \
    X(Query, "Query [XG]", "1e1e1b49-7868-441f-a8f6-4c74686fbd30", Xg) \
    X(FMSlSw, "FM Slow Sweep [XG]", "275ee3fb-9002-4777-aed1-54551ab20c6a", Xg) \
    X(SyLeDo, "Sync Lead Double [XG]", "e7fca6eb-403d-449b-bb92-e67359bf3361", Xg) \
    X(Curse, "Curse [XG]", "66fd8f54-7947-4894-910a-76f5eba557b2", Xg) \
    X(OctBee, "Octave Beep [XG]", "2e4c5d42-1c82-4a38-9ff8-0af2677c0363", Xg) \
    X(SinLe2, "Sine Lead 2 [XG]", "ce2fe24c-0c0e-44b7-aaf1-a853f6ada92b", Xg) \
    X(SquLe3, "Square Lead 3 [XG]", "0739cc8e-0a0e-4763-9e73-253a6351f2fb", Xg) \
    X(SquLe4, "Square Lead 4 [XG]", "97635b22-e857-4ada-952f-34c1ee726810", Xg) \
    X(SawLe2, "Sawtooth Lead 2 [XG]", "18758f2d-8d52-403b-b2c6-ec38a79f1b99", Xg) \
    X(ThiSaw, "Thick Sawtooth [XG]", "fc256b81-2124-496c-8ee0-f0d0623a8492", Xg) \
    X(DynSaw, "Dynamic Sawtooth [XG]", "8c8e6423-6bae-4d87-9916-71dd84f9bc5b", Xg) \
    X(DigSaw, "Digital Sawtooth [XG]", "34e604fe-0855-41d8-ad9e-84dbc3942ca7", Xg) \
    X(BiLeXg, "Big Lead [XG]", "2956865e-250a-4beb-b77d-72c8464fcd5c", Xg) \
    X(HeaSyn, "Heavy Synth [XG]", "c62b6042-e628-4cc4-b8ec-a0643f50a18d", Xg) \
    X(WaSyXg, "Waspy Synth [XG]", "838706b2-6b76-461b-9d06-8522fe44ce3d", Xg) \
    X(Mondo, "Mondo [XG]", "e401ec9d-ff64-4296-a463-5250a4a195b9", Xg) \
    X(RezSaw, "Rezzy Sawtooth [XG]", "912833aa-fcd6-43b4-ab39-0dbcb580d2d3", Xg) \
    X(DouSaw, "Double Sawtooth [XG]", "66b77348-7999-43d3-85c7-fcca8c64b0f0", Xg) \
    X(ToyLea, "Toy Lead [XG]", "444d5bf5-9f33-4349-a0dc-545fb126b47f", Xg) \
    X(DimSaw, "Dim Sawtooth [XG]", "c5df4f6b-6d72-4ddf-a74a-434fb2720a52", Xg) \
    X(PulsSa, "Pulse Sawtooth [XG]", "9350080b-4c9e-4401-8c06-0680cc8fcb6e", Xg) \
    X(DrLead, "Dr. Lead [XG]", "154f3ec0-14c7-456e-b8f8-dc32eaad45dd", Xg) \
    X(VeloLe, "Velocity Lead [XG]", "95c22cc8-ea15-4d66-97a1-ae5782f8461a", Xg) \
    X(Digger, "Digger [XG]", "7c5ef95a-38ef-495a-8e54-cfbdfc185313", Xg) \
    X(Dunce, "Dunce [XG]", "94c00074-be76-431d-a1b3-ce12bae43ee1", Xg) \
    X(BraSaw, "Brass Sawtooth [XG]", "e4084b69-32eb-45e5-b564-78a19e05dec8", Xg) \
    X(SawRiv, "Sawtooth River [XG]", "5be54afc-f727-4de8-bc35-e6d1110229d9", Xg) \
    X(BrPuDo, "Brass Pulse Double [XG]", "ff11e3e3-f603-436d-b88e-ce8570896e03", Xg) \
    X(SawTru, "Sawtooth Trumpet [XG]", "c88f11de-8005-4e3f-914c-fc76daada098", Xg) \
    X(Hue, "Hue [XG]", "e176fd35-6fc4-43b3-9611-075a0cd2050e", Xg) \
    X(StrSaw, "Straight Sawtooth [XG]", "4324567d-e0cc-44e2-aedc-414cf4bd6c0f", Xg) \
    X(StrPul, "Straight Pulse [XG]", "295bb38f-817d-4915-a73a-7da43f11ed57", Xg) \
    X(Pwmani, "PWMania [XG]", "65644e39-c9b4-4ba8-afc9-d648dcc98e12", Xg) \
    X(ModSaw, "Mod Saw [XG]", "8216e266-f7dc-4b72-bbaa-7b4180790a2b", Xg) \
    X(Toad, "Toad [XG]", "12313938-c373-4d4a-ab80-c188c4c0101a", Xg) \
    X(FatOct, "Fat Octave [XG]", "395b5365-1dbd-4d8c-a9e6-230ae1b47871", Xg) \
    X(Overdo, "Overdose [XG]", "58dc9ecd-5a9f-445f-93e9-14f24b3607d8", Xg) \
    X(PWMDec, "PWM Decay [XG]", "e82f4a62-1570-4bcf-8661-d1cfdbcfb42e", Xg) \
    X(SawDec, "Saw Decay [XG]", "9212c990-0995-4abe-9adc-7804d8ee48c4", Xg) \
    X(FaSLXg, "Fat Saw Lead [XG]", "8d510d21-1877-4aba-96c7-1fbed2f71774", Xg) \
    X(DucLea, "Duck Lead [XG]", "2c838c6f-addd-4a20-8410-bf948672dd92", Xg) \
    X(BooSaw, "Boost Saw [XG]", "4692c9f9-3ffd-4d44-9461-105e9e58367b", Xg) \
    X(MrSaw, "Mr. Saw [XG]", "626b3dce-cefa-4483-bd00-6694ca29b35d", Xg) \
    X(ThSaLe, "Thin Saw Lead [XG]", "db37cbf5-f1a1-4ecb-b68e-42c51424258f", Xg) \
    X(MouSaw, "Mouth Saw [XG]", "81cbbf1f-4f9b-400b-be90-cb929e5fc482", Xg) \
    X(DrLea2, "Dr. Lead 2 [XG]", "c99790e1-aa67-42c9-8033-186784ed41ce", Xg) \
    X(SawUni, "Saw Unison [XG]", "29ee48c5-4ae6-4a50-ab50-b4bd15a1ee8b", Xg) \
    X(OcSLXg, "Octave Saw Lead [XG]", "68c13f81-f459-4972-9a09-9dd92a3cd9ad", Xg) \
    X(SeSaw1, "Sequenced Saw 1 [XG]", "b2102d91-16e4-44fd-90f4-be5342ac3916", Xg) \
    X(SeSaw2, "Sequenced Saw 2 [XG]", "181a7d1c-008e-4572-adf2-cdd20424beb1", Xg) \
    X(SiSaLe, "Simple Saw Lead [XG]", "4c6f3bae-66e8-4c72-8177-02f59e75bb86", Xg) \
    X(SeqAna, "Sequenced Analog [XG]", "2b1bcc41-676d-4e72-9427-5c79630bb743", Xg) \
    X(Novice, "Novice [XG]", "de173ab3-2c4a-46ef-aa97-7ee65dbb1c82", Xg) \
    X(VeSyXg, "Vent Synth [XG]", "b5813ea3-91ae-4534-b253-22d1040d81c6", Xg) \
    X(PurLea, "Pure Lead [XG]", "355132e7-77c3-401e-9b68-e074d273233a", Xg) \
    X(ElePri, "Electro Primitive [XG]", "6ff4a1bd-4b97-4c01-b52c-059ea8b15f0e", Xg) \
    X(SalLea, "Salt Lead [XG]", "43cd74a3-7181-4c91-8342-84569b657291", Xg) \
    X(Rubby, "Rubby [XG]", "1e6a4b95-9a21-45a2-b734-90d459dd18b9", Xg) \
    X(HardSy, "Hard Sync [XG]", "3a8baf68-0778-43c1-a539-e1b3bd978dbf", Xg) \
    X(DistLe, "Distorted Lead [XG]", "1e6c9731-675c-4d65-b970-123dbc2c6e1f", Xg) \
    X(WiLeXg, "Wire Lead [XG]", "ce2df303-9c5d-4f21-a86a-67adc59ca8d5", Xg) \
    X(SynPlu, "Synth Pluck [XG]", "603bb3a0-9513-4fc6-8aa9-a1fa884b7e87", Xg) \
    X(ThSyLe, "The Sync Lead [XG]", "0098957b-fdb7-4d17-bcd8-dc13e8cbdac5", Xg) \
    X(SynAah, "Synth Aahs [XG]", "71ce6c13-7822-4448-ae3a-50a86887a4ba", Xg) \
    X(VoLeXg, "Vox Lead [XG]", "4e6a580b-1cd5-4b9b-ba91-db2698bb01de", Xg) \
    X(BreLay, "Breathy Layer [XG]", "897adf84-7e51-45eb-8d39-44393fca1523", Xg) \
    X(Cyphe1, "Cypher 1 [XG]", "400786b1-390d-43d4-9542-d2dbddcceb68", Xg) \
    X(Cyphe2, "Cypher 2 [XG]", "66b73164-81bd-44d9-9f61-9d521646203f", Xg) \
    X(Cyphe3, "Cypher 3 [XG]", "d67327d1-c9bd-4670-b362-f6b211075c3a", Xg) \
    X(SupCyp, "Super Cypher [XG]", "27e19762-8e1a-4038-8407-b65075f30160", Xg) \
    X(FiLeSo, "Fifths Lead Soft [XG]", "644fc9f8-adcc-48ab-91ff-af52a06d450a", Xg) \
    X(BiFive, "Big Five [XG]", "d848b62d-bdda-4b25-8d13-a9939cfa32d2", Xg) \
    X(BigLow, "Big & Low [XG]", "ff2cae92-960a-451b-a8ab-54cf014537ff", Xg) \
    X(FaPeXg, "Fat & Perky [XG]", "08cacdda-4a09-4dad-9144-ef2bc6e868ee", Xg) \
    X(SofWhi, "Soft Whirl [XG]", "dec0a79e-0e94-4168-9931-13c3d6d54a82", Xg) \
    X(Cant, "Cant [XG]", "67acda03-aee2-4c96-9fb6-3db923e0d378", Xg) \
    X(Mogul, "Mogul [XG]", "2009bfc0-ff7c-40c6-8c36-3f185bd5fa7c", Xg) \
    X(Distan, "Distance [XG]", "21087da3-bb6c-440b-8c1b-05f1e02ebbd9", Xg) \
    X(SyncBL, "Sync B&L [XG]", "1ef95a33-ae54-416d-b4ec-51d842e427fe", Xg) \
    X(BasLea, "Bass Lead [XG]", "d8fed74b-209f-4125-b35b-ab7e44731966", Xg) \
    X(Fantas, "Fantasy [XG]", "68d617ef-4dad-4e57-8ef0-4924d1a7e378", Xg) \
    X(Libra, "Libra [XG]", "46db08c3-1cfd-45b6-a715-5f4ad3728e44", Xg) \
    X(BelPad, "Bell Pad [XG]", "1a98982a-e79f-4058-9437-2ebb229f4f8d", Xg) \
    X(ThiPad, "Thick Pad [XG]", "3ff4782b-db3e-4661-9f76-74e373d71f3a", Xg) \
    X(SofPad, "Soft Pad [XG]", "27096896-86d3-4fb3-87bf-e4c1c59d855e", Xg) \
    X(SiPaXg, "Sine Pad [XG]", "1ed7257e-1f9a-4495-8d2c-87aa73b990bb", Xg) \
    X(Vishnu, "Vishnu [XG]", "c62648bb-1a5e-4315-93b3-dfe31ac31509", Xg) \
    X(HoPaXg, "Horn Pad [XG]", "5864f38d-7956-408d-9c0f-b4c97ff6200d", Xg) \
    X(RotaSt, "Rotary Strings [XG]", "edb41913-6e50-4499-baf0-a54f90893530", Xg) \
    X(LiPXg1, "Light Pad [XG 1]", "57a24716-0aef-43db-b832-30fb5b80f268", Xg) \
    X(PoPa80, "Poly Pad 80 [XG]", "f455e8e7-8c60-4f83-999a-eca4cab227f8", Xg) \
    X(CliPad, "Click Pad [XG]", "324877aa-78d5-43c5-9ae0-14e38795ec23", Xg) \
    X(AnaPad, "Analog Pad [XG]", "391c1a89-4ae4-4859-959c-082a196f2c49", Xg) \
    X(SquPad, "Square Pad [XG]", "83634572-ccf3-4810-a085-cf7cf6576c9b", Xg) \
    X(SnoPad, "Snow Pad [XG]", "b3f699ec-38d3-4d59-9c13-05f24ba066ec", Xg) \
    X(Pixie, "Pixie [XG]", "b906a596-a136-42db-bc07-aa46ffd14802", Xg) \
    X(Pisces, "Pisces [XG]", "934a935e-a7ed-441c-a1d4-41e6a2efd954", Xg) \
    X(Spiral, "Spiral [XG]", "14148c06-69bf-4908-8f72-782e959d4645", Xg) \
    X(PoSyP2, "Poly Synth Pad 2 [XG]", "5947ca56-4368-479e-866d-dd1502bcbf4e", Xg) \
    X(PoSyPK, "Poly Synth Pad King [XG]", "e8a380c3-822b-4d87-b27b-5d7eb79b0d6c", Xg) \
    X(Heaven, "Heaven [XG]", "c0ecaad8-9a94-4af3-90f5-59bda593afa8", Xg) \
    X(LiPXg2, "Light Pad [XG 2]", "5e6f8353-bf78-4696-bafa-c5bff5234ff3", Xg) \
    X(ItopXg, "Itopia [XG]", "afd59336-a1b6-4fef-9ecd-5f7ff487c1e5", Xg) \
    X(CCPad, "CC Pad [XG]", "71bacdf6-29b0-4353-8f81-75ffb4a35c6d", Xg) \
    X(CosPad, "Cosmic Pad [XG]", "a78fba3f-6051-44de-9565-ec980c36642e", Xg) \
    X(AahPad, "Aah Pad [XG]", "31fc77b5-612c-42d6-b107-8c832308731c", Xg) \
    X(OohPad, "Ooh Pad [XG]", "7c772f67-5208-4fa7-9625-b2f1384fc4f9", Xg) \
    X(OohAah, "Ooh Aah [XG]", "36997abb-23f5-4c74-8087-df872586a476", Xg) \
    X(Glacie, "Glacier [XG]", "c5c53588-23cc-48b9-a94a-88ab31b95c40", Xg) \
    X(GlaPad, "Glass Pad [XG]", "c6fc0c1b-224d-4c53-b9d0-b18769f18504", Xg) \
    X(SquTwa, "Square Twang [XG]", "c01a0632-71e9-4562-b776-ea5efebd23e3", Xg) \
    X(SquPa8, "Square Pad 8 [XG]", "0a7709c8-3d30-4d6f-bcda-2f6c955183ef", Xg) \
    X(TiPaXg, "Tine Pad [XG]", "0fc8f998-5276-4c4c-9f94-e59465d88276", Xg) \
    X(PanPa1, "Pan Pad [XG]", "9cadee8a-291d-4a74-9b9c-b72472c1a7a4", Xg) \
    X(Queeve, "Queever [XG]", "c25dff89-efd8-4f44-bc31-a6262669cb75", Xg) \
    X(Tiu, "Tiu [XG]", "d941cb76-ff70-43d2-b947-bede8a5ea86b", Xg) \
    X(Aries, "Aries [XG]", "83722bed-ea27-48a2-a204-ecf0c25e8409", Xg) \
    X(ChoPad, "Chorus Pad [XG]", "911ca6e9-7da4-48fc-87cf-19c55bbaf966", Xg) \
    X(ShwiXg, "Shwimmer [XG]", "7b0925f3-2408-4618-8802-9bcfdbea88af", Xg) \
    X(ConvXg, "Converge [XG]", "555c46a0-4e0a-45be-930b-1552efdb3f48", Xg) \
    X(PoPaXg, "Polar Pad [XG]", "63763a65-30fd-46d2-b0ed-5cf171c42aa2", Xg) \
    X(Sweepy, "Sweepy [XG]", "d799dee8-2fd6-453a-9553-49f3df9fa600", Xg) \
    X(Celesl, "Celestial [XG]", "96188ac1-e4b5-410e-94e8-1e03c7149437", Xg) \
    X(Monsoo, "Monsoon [XG]", "9f420e70-9a9d-4e38-8ecc-2517d4b67f3d", Xg) \
    X(Io, "Io [XG]", "b2df582c-4843-4b5f-abca-67778cddc012", Xg) \
    X(ClPaXg, "Clavi Pad [XG]", "78cb6f39-27f0-41a1-9b87-d60f644d49ae", Xg) \
    X(HaRaXg, "Harmo Rain [XG]", "44220c22-6f31-4198-862d-7ada3a0c0db5", Xg) \
    X(AfrWin, "African Wind [XG]", "edae1d5b-4993-4b90-8848-27720591ba09", Xg) \
    X(Carib, "Carib [XG]", "52ea7dca-77bc-43d9-9983-766a31b3818b", Xg) \
    X(ProlXg, "Prologue [XG]", "83287f53-2669-488e-82d8-dd55dec92319", Xg) \
    X(AnceXg, "Ancestral [XG]", "40801054-731c-4add-a431-b7b35ff46e83", Xg) \
    X(RaveXg, "Rave [XG]", "34bf3150-437c-4ae3-b8e9-e528cf3190d5", Xg) \
    X(Fairy, "Fairy [XG]", "1907c5c4-e254-47dc-9dbb-c173ae68a5fa", Xg) \
    X(Hermit, "Hermit [XG]", "1e3d90ba-b5b1-4366-82a3-05e380adf62c", Xg) \
    X(SyDrCo, "Synth Drum Comp [XG]", "67ad21f8-d5ba-43df-a28d-1a90a965dfb5", Xg) \
    X(Popcor, "Popcorn [XG]", "852d5d8c-1015-4b35-ac66-89307bef18e3", Xg) \
    X(TinyBe, "Tiny Bells [XG]", "6626e476-6bc5-4023-ad70-5882e8443ef1", Xg) \
    X(RounGl, "Round Glockenspiel [XG]", "92d4e04f-fd84-4928-b082-721bf23b80c6", Xg) \
    X(GlocCh, "Glockenspiel Chimes [XG]", "aae41275-8cd9-40b8-b265-9c69b6ee03d3", Xg) \
    X(ClBeXg, "Clear Bells [XG]", "39ac3f9a-bd6d-45d7-a414-2ff5189066ff", Xg) \
    X(ChorBe, "Chorus Bells [XG]", "90cbe6a9-7d81-4860-bb3f-1b3a99d5ee8d", Xg) \
    X(SyMaXg, "Synth Mallet [XG]", "059d3100-bc9d-4b32-b24a-582793490cf4", Xg) \
    X(SoCrXg, "Soft Crystal [XG]", "0e4d3ca3-965a-43b2-8f66-4d54ed3a408c", Xg) \
    X(LoudGl, "Loud Glockenspiel [XG]", "83011f30-e44f-432b-be8b-cee22702cd08", Xg) \
    X(ChBeXg, "Christmas Bells [XG]", "3200c5d7-d962-4ab7-946c-9fc8e895a59d", Xg) \
    X(VibrBe, "Vibraphone Bells [XG]", "375abbda-6b0b-4f59-8208-0b2b568a1fdb", Xg) \
    X(DigiBe, "Digital Bells [XG]", "39fdf3a6-c15c-4721-83b1-c3dcc1bcf625", Xg) \
    X(AiBeXg, "Air Bells [XG]", "4a54432e-932a-4a1f-b988-b7bd89e6883d", Xg) \
    X(BeHaXg, "Bell Harp [XG]", "c308e056-1c57-4554-94bf-1f5891cdb166", Xg) \
    X(GameXg, "Gamelimba [XG]", "990898c5-c688-40d2-bc77-54af659c99ea", Xg) \
    X(BounXg, "Bounce [XG]", "9f8e808a-d7c8-46be-8a25-54f838b8a0c7", Xg) \
    X(AnalBe, "Analog Bell [XG]", "fff7e464-6431-482f-b2fc-220738af8def", Xg) \
    X(WaAtXg, "Warm Atmosphere [XG]", "c96bca5b-2a8c-4077-b514-f906e5cfc75f", Xg) \
    X(HollRe, "Hollow Release [XG]", "1f5fbb4d-3bea-4fc3-83d8-406edd5cf23b", Xg) \
    X(NyElPi, "Nylon Electric Piano [XG]", "864b18e6-b8c3-4269-a7ae-e129c5205f58", Xg) \
    X(NyHaXg, "Nylon Harp [XG]", "84a23f23-b3d9-4d6e-b5ca-f18fa9942697", Xg) \
    X(HarVox, "Harp Vox [XG]", "5191b9a7-94b4-4f75-9974-9faa66d1701e", Xg) \
    X(AtmPad, "Atmosphere Pad [XG]", "8ed63af7-66ba-4eb8-84a0-34357ef02d52", Xg) \
    X(Planet, "Planet [XG]", "08299c88-d307-4592-a5cd-a91398607f20", Xg) \
    X(Lyra, "Lyra [XG]", "e7e9ab4a-7ad3-42f6-b5c7-185b1ccd753f", Xg) \
    X(Akasak, "Akasaka [XG]", "cd342d77-1ed0-45e0-92d0-b94046f56f8e", Xg) \
    X(DigBer, "Digital Bermuda [XG]", "baeefefb-7e00-4f9f-b80b-f6da9737c4b7", Xg) \
    X(CloPad, "Cloud Pad [XG]", "9627f5d8-aa09-409e-b2eb-9933c0aedbbb", Xg) \
    X(PulsKe, "Pulse Key [XG]", "e3dd2d1f-f5e7-4792-b977-50b616b88d5e", Xg) \
    X(NoPiXg, "Noise Piano [XG]", "76a0130a-8f88-4c51-bbf0-73291dadbd00", Xg) \
    X(FanBel, "Fantasy Bells [XG]", "f1cd425b-c14a-4a24-ba4d-1e16c59e3ed2", Xg) \
    X(ShStXg, "Shining Star [XG]", "3e27b00f-69ae-4206-b6ea-ba230bae6a7b", Xg) \
    X(BriSta, "Bright Stab [XG]", "57da65fe-6a0f-414d-85f3-adeb6332aef3", Xg) \
    X(Smokey, "Smokey [XG]", "10c6426e-9d5b-4436-9635-3d14a1d551f6", Xg) \
    X(GobSyn, "Goblins Synth [XG]", "e6ddea7e-b759-42a3-8ac4-096939f04709", Xg) \
    X(Creepe, "Creeper [XG]", "b2fddaff-618e-4422-8c9f-49de49f67dfa", Xg) \
    X(RinPad, "Ring Pad [XG]", "5a8e7200-01e1-4861-81d4-a3530bbf0d96", Xg) \
    X(Ritual, "Ritual [XG]", "a0b7e7f0-c62f-41cf-8d09-ae3668d08616", Xg) \
    X(ToHeav, "To Heaven [XG]", "bce4206e-7c38-437f-8a32-520fef3dfc3c", Xg) \
    X(MilWay, "Milky Way [XG]", "473126dd-6d98-4933-8b0e-239c705c70c1", Xg) \
    X(Night, "Night [XG]", "c090b8f4-e471-40a8-9cfe-b00e516eabc9", Xg) \
    X(Gliste, "Glisten [XG]", "6db39af3-6462-45f8-bf6a-b966725473d2", Xg) \
    X(Puffy, "Puffy [XG]", "8f47adee-8c01-4b95-80e8-e3ce8b33f85c", Xg) \
    X(Mimicr, "Mimicry [XG]", "9fbad469-e220-420e-97b5-409e907d9eae", Xg) \
    X(Parasi, "Parasite [XG]", "5f6ccd1f-32f5-45bb-b9f2-953bfebdcce2", Xg) \
    X(Cicada, "Cicada [XG]", "401f56b6-ef80-48f3-9909-c852fe5a125a", Xg) \
    X(Beacon, "Beacon [XG]", "6b63d59f-300f-465c-b02a-f8d836c9972a", Xg) \
    X(GobTal, "Goblins' Talk [XG]", "a3ff7e5f-c40d-4eda-95f1-6540b8c94848", Xg) \
    X(Temple, "Temple [XG]", "3a0fa302-1677-40b0-93ec-6c846704598d", Xg) \
    X(BelCho, "Bell Choir [XG]", "11356f20-3b72-4b51-a62f-5ced4ed2abe1", Xg) \
    X(Dharma, "Dharma [XG]", "8df752cf-beec-42c9-bdd6-4aed735b769e", Xg) \
    X(Echoe2, "Echoes 2 [XG]", "24fe99ce-6e01-4640-ba56-28b3d43273ff", Xg) \
    X(EcPaXg, "Echo Pan [XG]", "e9c7ef7a-2858-4b69-ad05-d279713849d0", Xg) \
    X(EchoBe, "Echo Bells [XG]", "f9754734-2a58-4f12-a970-b91cc7110d43", Xg) \
    X(BigPa1, "Big Pan [XG]", "f88e23cf-b560-404d-9f66-db474071976c", Xg) \
    X(SynPia, "Synth Piano [XG]", "10875373-03d9-4f54-8cbc-e4ddfda48d15", Xg) \
    X(Creati, "Creation [XG]", "39e0377e-88f4-4aa0-b026-05fd604334a0", Xg) \
    X(StDuXg, "Star Dust [XG]", "1dc7960c-3447-449b-a03d-9148c00c5bc1", Xg) \
    X(ResoPa, "Resonant & Panning [XG]", "596d3a60-d8e2-4c8c-ad46-bab23ce5eb0f", Xg) \
    X(AnaEch, "Analog Echo [XG]", "1306095f-70ca-4e78-8949-6adc93840a13", Xg) \
    X(Starz, "Starz [XG]", "dbd6428d-158c-4d93-b9e1-21f55d4a49ba", Xg) \
    X(Odin, "Odin [XG]", "fd8c72a1-71aa-4527-b048-7de8227d102a", Xg) \
    X(DetuSi, "Detuned Sitar [XG]", "be2222d7-a120-4460-b3e4-14f3f1ead32c", Xg) \
    X(Sit2Xg, "Sitar 2 [XG]", "7429888b-a3f0-4b70-a8a5-ea4db460d13a", Xg) \
    X(Bhuj, "Bhuj [XG]", "c393ca61-3f56-4d98-abb2-54a5fd85f2d6", Xg) \
    X(RagSyn, "Raga Synth [XG]", "a31dcded-ba91-4244-a3ff-555ac9f4b6ca", Xg) \
    X(TambXg, "Tambra [XG]", "06e9d134-f669-4aa9-9a26-1944d9022a1e", Xg) \
    X(TamaXg, "Tamboura [XG]", "89390efc-de04-436e-8841-549849e7be22", Xg) \
    X(MuBaXg, "Muted Banjo [XG]", "13675d6b-a7f4-4fbf-bb37-603e36c51f33", Xg) \
    X(EleBan, "Electric Banjo [XG]", "1af997a0-8ea4-4930-adb6-afeb273cdd00", Xg) \
    X(RabaXg, "Rabab [XG]", "f76d23a2-c4de-44c4-a6b6-e7934d2c1106", Xg) \
    X(GopiXg, "Gopichant [XG]", "71eaad10-53a5-482d-8aec-fe7c6e976880", Xg) \
    X(OudXg, "Oud [XG]", "d1e31650-2452-4cb9-850c-5307d91b5d8e", Xg) \
    X(PiPaXg, "Pi Pa [XG]", "1bf2d50c-b3d8-42f8-90e5-4c3cf3f2229d", Xg) \
    X(TsugXg, "Tsugaru [XG]", "9a94cb83-93ed-48fc-950a-13831a2be4ae", Xg) \
    X(FMKoto, "FM Koto [XG]", "07392369-7531-4a4b-8cc0-1c6f8eaebbdd", Xg) \
    X(TaiKin, "Taisho-kin [XG]", "359aeba3-75bb-4f63-af6f-8023594fb05e", Xg) \
    X(KanoXg, "Kanoon [XG]", "72044f1e-7690-4bfd-b72c-6b79afdcaa72", Xg) \
    X(Zheng, "Zheng [XG]", "8af9cb3a-e512-48a7-b5af-fd4b5aafe816", Xg) \
    X(BigKal, "Big Kalimba [XG]", "5e0e8527-1e13-46bc-a297-9201d22f989b", Xg) \
    X(Thistl, "Thistle [XG]", "e5a88bb2-bd59-45a9-a56e-954e91f4ca9a", Xg) \
    X(Sheng, "Sheng [XG]", "5073ee18-089e-4e4e-8a5b-6d09ef2d49e2", Xg) \
    X(ErHuXg, "Er Hu [XG]", "6037e300-0ccc-4301-a759-73a7d69eb2f1", Xg) \
    X(BanHu, "Ban Hu [XG]", "e0a5f255-85a4-4b61-b55a-ef231721caf4", Xg) \
    X(JingHu, "Jing Hu [XG]", "f142a65f-f468-4dc4-a0de-e10c6197a2f2", Xg) \
    X(Sha2Xg, "Shanai 2 [XG]", "e6bbb889-08b7-4eb8-805c-307398fa0f44", Xg) \
    X(PungXg, "Pungi [XG]", "31e8cd7e-b3d1-4196-a4a5-f92ad2af5e5f", Xg) \
    X(HichXg, "Hichiriki [XG]", "d07b0413-4be9-4fc0-bbae-872f69020097", Xg) \
    X(SuoNa, "Suo Na [XG]", "36dd101c-cd54-4c9a-bb94-3e9c1f260cdc", Xg) \
    X(TicBel, "Tickle Bell [XG]", "1fb40ed2-f1ad-4a2a-8342-de2bb4b57528", Xg) \
    X(BonaXg, "Bonang [XG]", "20a796d1-8c94-4283-bdac-49a3d008e84e", Xg) \
    X(Altair, "Altair [XG]", "46d62cc5-4158-41a1-bccb-79b5986e3e9f", Xg) \
    X(GameGo, "Gamelan Gongs [XG]", "9fca7724-78c4-48a1-a49c-de8a2a499007", Xg) \
    X(StGaGo, "Stereo Gamelan Gongs [XG]", "477c7c30-a902-44bc-bedc-3193a34bf9c9", Xg) \
    X(RaCyXg, "Rama Cymbal [XG]", "cd46ff35-325f-4f97-af1e-4df29544f099", Xg) \
    X(AsiBel, "Asian Bells [XG]", "c40c2cb0-adf1-45ae-a030-e6d7b1c31ec0", Xg) \
    X(AtarXg, "Atarigane [XG]", "591da4ca-6a04-4dcc-afcf-f7d3bebbcf81", Xg) \
    X(Tablas, "Tablas [XG]", "de6d32c3-705c-4d2d-9388-e93ab74f3eda", Xg) \
    X(GlaPer, "Glass Percussion [XG]", "a2645cb7-fe7f-4a49-86d5-3750b98354ce", Xg) \
    X(ThaBel, "Thai Bells [XG]", "5dbf87ee-fa89-4a52-a320-f7e2297944f9", Xg) \
    X(CastXg, "Castanets [XG]", "24f7b6ce-e6ee-461c-83ea-6cf6e3e607e8", Xg) \
    X(GraCas, "Gran Cassa [XG]", "da0e1814-a069-41e7-881f-63b27ffbe7b0", Xg) \
    X(MeT2Xg, "Melodic Tom 2 [XG]", "77651710-8960-4bbd-bfda-6297241a7041", Xg) \
    X(ReToXg, "Real Tom [XG]", "27df70aa-4eff-41bc-8218-6abb7d48d170", Xg) \
    X(RoToXg, "Rock Tom [XG]", "c3affbfc-2f97-4187-a2c6-8581503fe0f2", Xg) \
    X(TimSSe, "Tim's Set [XG]", "774f1e01-8b44-4db8-b92e-bedf73269dc1", Xg) \
    X(AnaTom, "Analog Tom [XG]", "c0dc1544-c423-4096-bd21-9a519799bf65", Xg) \
    X(ElecPe, "Electronic Percussion [XG]", "a88622ef-a1e2-4e6b-998f-1b1318a12759", Xg) \
    X(SynPer, "Synth Percussion [XG]", "21f9b564-105e-4e1f-b458-dadd8c2ce0d7", Xg) \
    X(ReC2Xg, "Reverse Cymbal 2 [XG]", "2b0cf947-62cb-4571-b02f-d9362d573df2", Xg) \
    X(ReC3Xg, "Reverse Cymbal 3 [XG]", "c17fc681-552d-41b1-99b8-d5e15f4140e4", Xg) \
    X(ReS1Xg, "Reverse Snare 1 [XG]", "31935a2d-9aac-4f80-bd88-3d736d66f92e", Xg) \
    X(ReS2Xg, "Reverse Snare 2 [XG]", "a644b2a6-11f1-477d-b5de-9d836a2ff7fc", Xg) \
    X(ReK1Xg, "Reverse Kick 1 [XG]", "08a11651-0615-4497-a897-104989894f13", Xg) \
    X(ReCBaD, "Reverse Concert Bass Drum [XG]", "6a62ae15-ba86-4632-a973-257b41d77ce5", Xg) \
    X(ReT1Xg, "Reverse Tom 1 [XG]", "c6c2dd3f-308f-40c9-b8e0-51b2394417e1", Xg) \
    X(ReT2Xg, "Reverse Tom 2 [XG]", "29fce317-3e2d-4227-a897-47c8fe6c5e27", Xg) \
    X(CutNoi, "Cutting Noise [XG]", "d3b475c0-ce5a-48ec-b1a0-883391843a9b", Xg) \
    X(CutNo2, "Cutting Noise 2 [XG]", "030d704e-6206-467d-af15-905e0619e75d", Xg) \
    X(DisCuN, "Distorted Cutting Noise [XG]", "aa2e3047-94a6-43e7-bb8e-d9b72f5b3f45", Xg) \
    X(StSlXg, "String Slap [XG]", "9d912a86-f885-4a2b-9e65-4c51f68fe3b9", Xg) \
    X(BaSlXg, "Bass Slide [XG]", "d4dd9c60-5e96-42e4-86c2-f78fcadb4c4f", Xg) \
    X(PiScXg, "Pick Scrape [XG]", "a9076f4c-0dcd-4e16-9fc6-4332fbd8257c", Xg) \
    X(FlKCXg, "Flute Key Click [XG]", "2eb3545e-b176-484d-af35-6cf8acc2b320", Xg) \
    X(Shower, "Shower [XG]", "307a8f12-7744-4c67-9fc9-fbcdfba6932b", Xg) \
    X(ThunXg, "Thunder [XG]", "dedcf289-f0e5-4c3e-a7b9-e31e09ec3f3c", Xg) \
    X(WindXg, "Wind [XG]", "fb9c8d95-cf26-467f-8f9d-e1bdd878aee6", Xg) \
    X(StreXg, "Stream [XG]", "95827cb3-719e-442f-b5a7-4dd72993558e", Xg) \
    X(BubbXg, "Bubble [XG]", "23758bb3-0a37-4e59-bb7d-1d0a57017c15", Xg) \
    X(Feed, "Feed [XG]", "2f6ba3d3-953c-4f03-a81d-8cbf3d7c4574", Xg) \
    X(Cave, "Cave [XG]", "9c0f9663-5619-47d7-b887-9fe1bdd3bea7", Xg) \
    X(DogXg, "Dog [XG]", "107372a4-4eb8-492d-8e53-b9ca7ba48d5b", Xg) \
    X(Horse, "Horse [XG]", "d871c724-6de4-44b8-a824-486cc32d2972", Xg) \
    X(BiT2Xg, "Bird Tweet 2 [XG]", "5d1a9bf2-0a2b-40f7-8b29-88c6537f7b36", Xg) \
    X(KittXg, "Kitty [XG]", "81664fde-70c8-4507-845f-2771a7cb69de", Xg) \
    X(GrowXg, "Growl [XG]", "a66047c2-9a44-4c79-bcbe-4f1f9c7c022c", Xg) \
    X(Haunte, "Haunted [XG]", "b3fbde8f-a492-47ee-b9bb-ce826986aa43", Xg) \
    X(Ghost, "Ghost [XG]", "4c4c8f0f-36fd-41c1-aa04-eaff75137a6c", Xg) \
    X(Maou, "Maou [XG]", "344d1c46-1d16-4cb0-a8d0-6a582b6c7041", Xg) \
    X(Insect, "Insects [XG]", "8d081a07-de7a-4918-8fcb-c5510aa7705e", Xg) \
    X(Bacter, "Bacteria [XG]", "4a058624-b762-4dac-b6f2-7bb94a9102cb", Xg) \
    X(PhoCal, "Phone Call [XG]", "bed596de-6a65-4d16-9b14-4b71c58feef0", Xg) \
    X(DooSqu, "Door Squeak [XG]", "d70cf463-4fdf-4946-9a93-9c8efdd29261", Xg) \
    X(DooSla, "Door Slam [XG]", "16298c5f-de92-4a49-af47-4237026c57d9", Xg) \
    X(ScrCut, "Scratch Cut [XG]", "11cecd88-d909-4339-978e-5e9fbe7b9329", Xg) \
    X(ScrSpl, "Scratch Split [XG]", "c9611428-5bc1-44a7-8278-aaab953bbff5", Xg) \
    X(WiChXg, "Wind Chime [XG]", "f95fc82f-222f-48bc-98e1-dcd5b353962d", Xg) \
    X(TeR2Xg, "Telephone Ring 2 [XG]", "e000bb51-0936-4229-a16e-ebcf7d0f923a", Xg) \
    X(AnoScr, "Another Scratch [XG]", "279a7717-d1af-4539-b034-1222f4f1ea52", Xg) \
    X(TurTab, "Turn Table [XG]", "dad3d106-a382-4bdc-9813-c205f7c728cb", Xg) \
    X(CaEnIg, "Car Engine Ignition [XG]", "aac04544-9338-4edf-8877-b1f2a8306bc9", Xg) \
    X(CaTiSq, "Car Tires Squeal [XG]", "8251a3be-bcc8-4d62-b5a5-1e80c5d2b3f7", Xg) \
    X(CarPag, "Car Passing [XG]", "101927be-0546-4603-9d44-5e88bf498d32", Xg) \
    X(CaCrXg, "Car Crash [XG]", "c650687e-dbc1-4735-9ef1-ae84b9d468f1", Xg) \
    X(SireXg, "Siren [XG]", "85e0593e-51da-40a8-bf8a-9dacb78a5f0f", Xg) \
    X(TraiXg, "Train [XG]", "8ccbbd9d-85ea-4e52-af46-0771e68c442d", Xg) \
    X(JetPla, "Jet Plane [XG]", "5d70ff3e-44f5-4536-a32d-6a29d788d48a", Xg) \
    X(StarXg, "Starship [XG]", "21549fc9-761b-41af-8159-4a72405b37a2", Xg) \
    X(Burst, "Burst [XG]", "d097cc02-8b9c-4f6d-a068-583661e0537d", Xg) \
    X(RolCoa, "Roller Coaster [XG]", "554e8976-2f33-49ab-993d-f9ad479f21eb", Xg) \
    X(Submar, "Submarine [XG]", "5a7d0c1a-1180-45d7-91e3-04ff2de4011a", Xg) \
    X(Connec, "Connectivity [XG]", "90103bf7-8909-4dd3-b951-88019d0c950b", Xg) \
    X(Myster, "Mystery [XG]", "2ba00034-f3e9-4d53-bc2a-cd7b0f9a0c67", Xg) \
    X(Chargi, "Charging [XG]", "8aa009a8-ad7d-4f73-b68b-9b1c3dc46ae1", Xg) \
    X(Laugh, "Laugh [XG]", "02e85f89-efb3-4491-95d7-94cb71c103ad", Xg) \
    X(Scream, "Scream [XG]", "667a5e16-ce83-46c8-96dd-06fcb2458cce", Xg) \
    X(PuncXg, "Punch [XG]", "96f0fbbb-b2db-4a85-a2a7-2bcdaad5c1de", Xg) \
    X(Heartb, "Heartbeat [XG]", "3b1458b8-f32b-40f3-aba4-a098f492cf03", Xg) \
    X(FootXg, "Footsteps [XG]", "48009459-58fa-4ea2-8f0d-f00ce1235aae", Xg) \
    X(App2Xg, "Applause 2 [XG]", "d9a47f83-85f2-43aa-a540-fef47d3d66de", Xg) \
    X(MaGuXg, "Machine Gun [XG]", "1aabda68-7312-4756-b25c-5c0db0cbbe4b", Xg) \
    X(LasGun, "Laser Gun [XG]", "df66c294-e2bd-4771-86ca-7f82e592d2f8", Xg) \
    X(ExplXg, "Explosion [XG]", "5846b2ab-1186-4570-851f-653f3580a776", Xg) \
    X(Firewo, "Firework [XG]", "97b6a206-8fa1-409a-bd43-ade2bbb44645", Xg) \
    X(Fireba, "Fireball [XG]", "561b2c7d-4db8-4054-8fcd-e876f3f87345", Xg) \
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
