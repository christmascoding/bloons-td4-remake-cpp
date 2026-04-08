package
{
   import com.google.analytics.*;
   import com.gskinner.motion.*;
   import fl.transitions.*;
   import fl.transitions.easing.*;
   import flash.display.*;
   import flash.events.*;
   import flash.external.*;
   import flash.geom.*;
   import flash.media.*;
   import flash.net.*;
   import flash.system.*;
   import flash.text.*;
   import flash.ui.*;
   import flash.utils.*;
   import mochi.as3.*;
   import ninjakiwi.mynk.*;
   import ninjakiwi.mynk.nk.*;
   import ninjakiwi.mynk.sharedDefinitions.*;
   
   public dynamic class BTD4 extends MovieClip
   {
      
      public var moremoneybtn:SimpleButton;
      
      public var pineapplebtn:MovieClip;
      
      public var mortartowerbtn:MovieClip;
      
      public var startrnd_btn:SimpleButton;
      
      public var loadbar:MovieClip;
      
      public var spinintro:MovieClip;
      
      public var gluebtn:MovieClip;
      
      public var supermonkeybtn:MovieClip;
      
      public var showRectBtn:SimpleButton;
      
      public var sandboxui:MovieClip;
      
      public var winpanel:MovieClip;
      
      public var spikesbtn:MovieClip;
      
      public var gluetowerbtn:MovieClip;
      
      public var monkeystorm:MovieClip;
      
      public var savegame_btn:SimpleButton;
      
      public var introclip:MovieClip;
      
      public var greyout:SimpleButton;
      
      public var challengepanel:MovieClip;
      
      public var tacktowerbtn:MovieClip;
      
      public var whereami:MovieClip;
      
      public var storeBtn:SimpleButton;
      
      public var soundeffects:MovieClip;
      
      public var areyousure:MovieClip;
      
      public var output:MovieClip;
      
      public var mortaraim_mc:MovieClip;
      
      public var endgamebtn:SimpleButton;
      
      public var shiptowerbtn:MovieClip;
      
      public var bombtowerbtn:MovieClip;
      
      public var createAccountBox:MovieClip;
      
      public var towerholder:MovieClip;
      
      public var roundinfo_mc:MovieClip;
      
      public var spikefactorybtn:MovieClip;
      
      public var bloonholder:MovieClip;
      
      public var trackPreviewmc:MovieClip;
      
      public var hitarea:MovieClip;
      
      public var chooseDiffBox:MovieClip;
      
      public var mainmenu:MovieClip;
      
      public var saveGameBox:MovieClip;
      
      public var wizardtowerbtn:MovieClip;
      
      public var holder:MovieClip;
      
      public var towerinfo:MovieClip;
      
      public var losepanel:MovieClip;
      
      public var beaconbtn:MovieClip;
      
      public var fastforwardbtn:MovieClip;
      
      public var pathhitmc:MovieClip;
      
      public var sndbtn2:MovieClip;
      
      public var moneytowerbtn:MovieClip;
      
      public var darttowerbtn:MovieClip;
      
      public var bulletholder:MovieClip;
      
      public var collectUnlockBox:MovieClip;
      
      public var towerplace:MovieClip;
      
      public var errorbox:MovieClip;
      
      public var bigbadrect:MovieClip;
      
      public var toweroptions:MovieClip;
      
      public var planetowerbtn:MovieClip;
      
      public var icetowerbtn:MovieClip;
      
      public var playarea:MovieClip;
      
      public var alertbox:MovieClip;
      
      public var dartlingtowerbtn:MovieClip;
      
      public var boomerangbtn:MovieClip;
      
      public var myMenu:ContextMenu;
      
      public var ourgame:ContextMenuItem;
      
      public var copyrightNotice:ContextMenuItem;
      
      public var prog:*;
      
      private const NK_GAME_ID:* = "BTD4";
      
      public var tracker:GATracker;
      
      public var ingame:Boolean;
      
      public var numThisLevel:int;
      
      public var bloonInterval:int;
      
      public var counter:int;
      
      public var bloonsSpawned:int;
      
      public var maxBloons:int;
      
      public var timeLastBloon:int;
      
      public var hasBooster:Boolean;
      
      public var lives:CryptScore;
      
      public var money:CryptScore;
      
      public var curLevel:CryptScore;
      
      public var endpanel:MovieClip;
      
      public var noMore:Boolean;
      
      public var currentTool:String;
      
      public var currentTower:Tower;
      
      public var bloonIndex:int;
      
      public var currentLowestDepth:*;
      
      public var haveCurTower:Boolean;
      
      public var mortarAim:Boolean;
      
      public var hasStorm:Boolean;
      
      public var gameMode:String;
      
      public var doubleCash:Boolean;
      
      public var ff:Boolean;
      
      public var challenge:int = 0;
      
      private var bloonBitmap:Bitmap;
      
      private var viewPort:Rectangle;
      
      internal var bombSnd:Sound = new BombSnd();
      
      internal var fireRingSnd:Sound = new FireRingSnd();
      
      internal var iceBlastSnd:Sound = new IceSnd();
      
      internal var pineappleSnd:Sound = new PineSnd();
      
      internal var ceramicSnd:Sound = new CeramicSnd();
      
      internal var zeppSmash:Sound = new ZeppSmash();
      
      public var zeppHit:Sound = new ZeppHitSnd();
      
      internal var music:Sound = new Btd4Music();
      
      internal var towerPlaceSnd:Sound = new TowerPlaceSnd();
      
      internal var rankUpSnd:Sound = new RankUpSnd();
      
      public var collectUnlockSnd:* = new CollectUnlockSnd();
      
      public var musChannel:SoundChannel;
      
      internal var pop1Snd:Sound = new Pop1();
      
      internal var pop2Snd:Sound = new Pop2();
      
      internal var pop3Snd:Sound = new Pop3();
      
      internal var pop4Snd:Sound = new Pop4();
      
      internal var tornadoSnd:Sound = new TornadoSnd();
      
      internal var sellTowerSnd:Sound = new SelltowerSnd();
      
      internal var sndMuted:Boolean = false;
      
      public var towerlist:Array;
      
      public var levelsArray:Array;
      
      public var levelHints:Array;
      
      public var bulletlist:Array;
      
      public var bloons:Array;
      
      public var bloonsTemp:Array;
      
      public var tracks:Array;
      
      public var numBloons:int;
      
      public var diff:String;
      
      public var trackNum:int;
      
      public var stormReady:Boolean;
      
      public var globSpeedMod:Number;
      
      public var poppedThisFrame:int;
      
      public var poppedThisFrameMax:int;
      
      public var runSlow:Boolean = false;
      
      public var apopWave:int = 1;
      
      public var COST_DART:int = 200;
      
      public var COST_TACK:int = 360;
      
      public var COST_BOMB:int = 700;
      
      public var COST_MORTAR:int = 825;
      
      public var COST_ICE:int = 380;
      
      public var COST_SUPER:int = 4000;
      
      public var COST_BOOMERANG:int = 400;
      
      public var COST_SPIKES:int = 30;
      
      public var COST_GLUE:int = 10;
      
      public var COST_PINEAPPLE:int = 25;
      
      public var COST_BEACON:int = 1000;
      
      public var COST_PLANE:int = 900;
      
      public var COST_SHIP:int = 600;
      
      public var COST_MONEYTOWER:int = 1000;
      
      public var COST_WIZARD:int = 550;
      
      public var COST_GLUETOWER:int = 300;
      
      public var COST_MONKEYSTORM:int = 1000;
      
      public var COST_DARTLINGGUN:int = 1250;
      
      public var COST_SPIKEFACTORY:int = 700;
      
      public var COST_DART_PIERCE_UPGRADE:int = 140;
      
      public var COST_DART_RANGE_UPGRADE:int = 90;
      
      public var COST_DART_SPIKE_UPGRADE:int = 300;
      
      public var COST_DART_TRIPLE_UPGRADE:int = 1100;
      
      public var COST_DARTLING_ACCURACY_UPGRADE:int = 250;
      
      public var COST_DARTLING_PIERCE_UPGRADE:int = 600;
      
      public var COST_DARTLING_SPEED_UPGRADE:int = 2500;
      
      public var COST_DARTLING_LASER_UPGRADE:int = 15000;
      
      public var COST_SPIKEFACTORY_SPEED_UPGRADE:int = 700;
      
      public var COST_SPIKEFACTORY_CAPACITY_UPGRADE:int = 600;
      
      public var COST_SPIKEFACTORY_HOT_UPGRADE:int = 350;
      
      public var COST_SPIKEFACTORY_STORM_UPGRADE:int = 7000;
      
      public var COST_WIZARD_INTENSESHOT_UPGRADE:int = 300;
      
      public var COST_WIZARD_FIREBALL_UPGRADE:int = 300;
      
      public var COST_WIZARD_TORNADO_UPGRADE:int = 2000;
      
      public var COST_WIZARD_TEMPEST_UPGRADE:int = 8000;
      
      public var COST_PLANE_PINEAPPLE_UPGRADE:int = 200;
      
      public var COST_PLANE_SPY_UPGRADE:int = 350;
      
      public var COST_PLANE_RATE_UPGRADE:int = 700;
      
      public var COST_PLANE_DARTSTORM_UPGRADE:int = 3500;
      
      public var COST_SHIP_GRAPESHOT_UPGRADE:int = 300;
      
      public var COST_SHIP_CROWSNEST_UPGRADE:int = 150;
      
      public var COST_SHIP_RANGE_UPGRADE:int = 180;
      
      public var COST_SHIP_BATTLESHIP_UPGRADE:int = 2000;
      
      public var COST_GLUE_STICKY_UPGRADE:int = 120;
      
      public var COST_GLUE_SOAK_UPGRADE:int = 200;
      
      public var COST_GLUE_CORROSIVE_UPGRADE:int = 300;
      
      public var COST_GLUE_SPLATTER_UPGRADE:int = 3000;
      
      public var COST_TACK_RATE_UPGRADE:int = 210;
      
      public var COST_TACK_RANGE_UPGRADE:int = 100;
      
      public var COST_TACK_BLADE_UPGRADE:int = 280;
      
      public var COST_TACK_FIRE_UPGRADE:int = 2500;
      
      public var COST_BOOMERANG_PIERCE_UPGRADE:int = 250;
      
      public var COST_BOOMERANG_GLAIVE_UPGRADE:int = 280;
      
      public var COST_BOOMERANG_SONIC_UPGRADE:int = 100;
      
      public var COST_BOOMERANG_SABRE_UPGRADE:int = 1850;
      
      public var COST_BOMB_SIZE_UPGRADE:int = 400;
      
      public var COST_BOMB_RANGE_UPGRADE:int = 200;
      
      public var COST_BOMB_MISSILE_UPGRADE:int = 210;
      
      public var COST_BOMB_MOABBUSTER_UPGRADE:int = 900;
      
      public var COST_MORTAR_ACCURACY_UPGRADE:int = 200;
      
      public var COST_MORTAR_RATE_UPGRADE:int = 250;
      
      public var COST_MORTAR_BLOONBUSTER_UPGRADE:int = 800;
      
      public var COST_MORTAR_BATTERY_UPGRADE:int = 2000;
      
      public var COST_ICE_ENHANCE_UPGRADE:int = 225;
      
      public var COST_ICE_PERMAFROST_UPGRADE:int = 100;
      
      public var COST_ICE_SNAP_UPGRADE:int = 400;
      
      public var COST_ICE_AURA_UPGRADE:int = 6000;
      
      public var COST_MONEY_MORENANAS_UPGRADE:int = 400;
      
      public var COST_MONEY_PLANTATION_UPGRADE:int = 1200;
      
      public var COST_MONEY_REPUBLIC_UPGRADE:int = 2500;
      
      public var COST_MONEY_BRF_UPGRADE:int = 10000;
      
      public var COST_SUPER_RANGE_UPGRADE:int = 1000;
      
      public var COST_SUPER_LASER_UPGRADE:int = 3500;
      
      public var COST_SUPER_PLASMA_UPGRADE:int = 4000;
      
      public var COST_SUPER_SUNGOD_UPGRADE:int = 20000;
      
      public var COST_BEACON_RANGE_UPGRADE:int = 500;
      
      public var COST_BEACON_DRUMS_UPGRADE:int = 1500;
      
      public var COST_BEACON_SEEINVIS_UPGRADE:int = 280;
      
      public var COST_BEACON_STORM_UPGRADE:int = 3500;
      
      public var RANGE_DART:int = 100;
      
      public var RANGE_TACK:int = 70;
      
      public var RANGE_SPIKEOPULT:int = 130;
      
      public var RANGE_BEACON:int = 120;
      
      public var RANGE_BOMB:int = 120;
      
      public var RANGE_ICE:int = 60;
      
      public var RANGE_SUPER:int = 140;
      
      public var RANGE_GLUE:int = 140;
      
      public var RANGE_BOOMERANG:int = 130;
      
      public var RANGE_SHIP:int = 180;
      
      public var RANGE_WIZARD:int = 120;
      
      public var RANGE_PLANE:int = 250;
      
      public var RANGE_DARTLINGGUN:int = 40;
      
      public var RANGE_SPIKEFACTORY:int = 120;
      
      public var SELL_RATE:Number = 0.8;
      
      public var STARTING_MONEY:int = 650;
      
      public var MAX_LIVES_EASY:int = 200;
      
      public var MAX_LIVES_MEDIUM:int = 150;
      
      public var MAX_LIVES_HARD:int = 100;
      
      public var COST_MULT_EASY:Number = 0.85;
      
      public var COST_MULT_MED:Number = 1;
      
      public var COST_MULT_HARD:Number = 1.08;
      
      public var MAX_LEVEL_EASY:int = 50;
      
      public var MAX_LEVEL_MEDIUM:int = 60;
      
      public var MAX_LEVEL_HARD:int = 75;
      
      public var getMoney:int = 1;
      
      public var max_level:int;
      
      private var XP_NEEDED:Array = [0,10,50,200,400,800,1200,1600,2200,3500,5000,7500,12000,18000,25000,35000,50000,70000,95000,125000,155000,195000,240000,285000,335000,390000,450000,500000,550000,600000,700000,800000,900000,1000000,1100000,1200000,1300000,1400000,1500000,1600000,1700000,1800000,1900000,2000000,2150000,2300000,2450000,2600000,2750000,2900000,3100000,3300000,3500000,3700000,3900000,4100000,4350000,4600000,4850000,5100000,5400000,5700000,6000000,6300000,6600000,6900000,7200000,7500000,8000000,9000000,10000000,11000000,13000000,16000000,20000000,30000000,60000000,100000000,140000000,180000000,220000000,260000000,300000000,400000000,600000000,1000000000,2000000000,3000000000,5000000000,8000000000,15000000000,30000000000,1000000000000,10000000000000000];
      
      public var limitTowers:Array = [1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1];
      
      public var userProfile:SharedObject;
      
      public var mochiUser:Object;
      
      public var NK_Items:Object;
      
      public var NK_Ids:Object;
      
      public var NKLoggedIn:Boolean;
      
      public var premiumItems:Object;
      
      public var savedGameObj:Object;
      
      public var freeplaymode:Boolean;
      
      internal var endRoundCount:int;
      
      internal var costmult:Number;
      
      public function BTD4()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,3,this.frame4,4,this.frame5,5,this.frame6,6,this.frame7,9,this.frame10,10,this.frame11,11,this.frame12);
         addEventListener(Event.ADDED_TO_STAGE,this.addedToStageResult);
      }
      
      public function hideRect(param1:Event) : *
      {
         this.x = 0;
         this.bigbadrect.x -= 1000;
         fps_mc.x -= 1000;
      }
      
      public function showRect(param1:Event) : *
      {
         this.x -= 1000;
         this.bigbadrect.x += 1000;
         fps_mc.x += 1000;
      }
      
      internal function addedToStageResult(param1:Event) : *
      {
         this.y = 20;
         this.globSpeedMod = 0;
         stage.quality = StageQuality.BEST;
         var _loc2_:* = loaderInfo.url;
         this.hasStorm = false;
         this.poppedThisFrame = 0;
         this.poppedThisFrameMax = 0;
         tabChildren = false;
         this.gameMode = "normalmode";
         this.doubleCash = false;
         this.hasBooster = false;
         this.NKLoggedIn = false;
         this.ff = false;
         this.lives = new CryptScore();
         this.money = new CryptScore();
         this.curLevel = new CryptScore();
         this.tracker = new GATracker(stage,"UA-626139-8","AS3",false);
         this.tracker.trackPageview("/BTD4");
         this.userProfile = SharedObject.getLocal("btd4");
         if(!this.userProfile.data.experience)
         {
            this.userProfile.data.experience = 0;
            this.userProfile.data.userRank = this.calcUserRank();
            this.userProfile.data.towerUnlocks = new Array(78);
            this.userProfile.data.towerUnlocks[0] = 1;
            this.userProfile.flush();
         }
         var _loc3_:* = true;
         var _loc4_:String = "4a0d131039aa2265";
         this.initMyNK();
         this.initItems();
      }
      
      protected function initMyNK() : void
      {
         MyNK.makeMyNKey(new NK_Gateway(this.NK_GAME_ID,false));
         MyNK.ey.uiHelper.waitForGame();
         MyNK.ey.addEventListener(Msg.DATA_INVALIDATED,this.loadData);
         MyNK.ey.addEventListener(Msg.SAVE_OK,this.saveOk);
         MyNK.ey.addEventListener(Msg.SAVE_ERROR,this.saveError);
         MyNK.ey.addEventListener(Msg.NEW_ITEM,this.newItemHandler);
         MyNK.ey.addEventListener(Msg.OLD_ITEM,this.oldItemHandler);
         addChild(MyNK.ey.displayObject);
         MyNK.ey.displayObject.y -= 20;
      }
      
      public function doCloseHS(param1:Event) : *
      {
         this.closeHS();
      }
      
      public function saveError(param1:Event) : *
      {
         if(this.saveGameBox.currentFrame == 2)
         {
            this.saveGameBox.gotoAndPlay(3);
         }
         this.errorbox.error_txt.text = "Something broke when trying to communicate with NinjaKiwi. If you don\'t particularly care, just close this box and keep playing, otherwise reload the page.";
         this.errorbox.visible = true;
      }
      
      public function checkSoundPrefs() : *
      {
         if(this.userProfile.data.soundMute)
         {
            this.output.sndbtn.gotoAndStop(2);
            this.output.musbtn.gotoAndStop(2);
         }
         if(this.userProfile.data.musicMute)
         {
            this.output.musbtn.gotoAndStop(2);
         }
      }
      
      public function startMusic() : *
      {
         var _loc1_:SoundTransform = null;
         if(!this.musChannel && !this.userProfile.data.musicMute)
         {
            this.musChannel = this.music.play(0,9999);
            _loc1_ = new SoundTransform(1,0);
            _loc1_.volume = 0.3;
            this.musChannel.soundTransform = _loc1_;
         }
      }
      
      public function loadData(param1:Event) : *
      {
         this.NKLoggedIn = true;
         this.mainmenu.premiumtab.doButtonUnlocks();
         this.mainmenu.extrastab.doButtonUnlocks();
         this.savedGameObj = MyNK.ey.user.data.stuff;
         this.finishGetRank();
         if(this.spinintro)
         {
            this.spinintro.updateBits();
         }
      }
      
      public function finishGetRank() : *
      {
         if(MyNK.ey.user.data.level > this.userProfile.data.userRank)
         {
            this.userProfile.data.userRank = MyNK.ey.user.data.level;
         }
         this.userProfile.data.towerUnlocks[0] = 1;
         var _loc1_:int = 1;
         while(_loc1_ < 31)
         {
            this.userProfile.data.towerUnlocks[_loc1_] = 0;
            _loc1_++;
         }
         _loc1_ = 0;
         while(_loc1_ < this.userProfile.data.userRank)
         {
            this.userProfile.data.towerUnlocks[_loc1_] = 1;
            _loc1_++;
         }
         this.checkForTowerUnlocks();
         if(MyNK.ey.user.data.xp > this.userProfile.data.experience)
         {
            this.userProfile.data.experience = MyNK.ey.user.data.xp;
         }
      }
      
      public function submitRank() : *
      {
         if(MyNK.ey.user.isLoggedIn())
         {
            MyNK.ey.user.saveScore(MyNK.ey.user.data.level,this.closeHS,false,"237");
         }
      }
      
      public function submitRound() : *
      {
         var _loc1_:String = this.getBoardId();
         if(MyNK.ey.user.isLoggedIn())
         {
            MyNK.ey.user.saveScore(this.curLevel.value,this.closeHS,true,_loc1_);
            MyNK.ey.user.showLeaderboard(_loc1_);
         }
      }
      
      public function showHS() : *
      {
         MyNK.ey.user.showLeaderboard("237");
      }
      
      public function closeHS() : *
      {
         this.greyout.visible = false;
         if(this.losepanel.currentLabel == "showendpanel")
         {
            this.losepanel.play();
         }
         else if(this.winpanel.currentLabel == "showwinpanel")
         {
         }
      }
      
      public function getBoardId() : *
      {
         var _loc1_:String = this.trackNum + this.diff;
         var _loc2_:String = "";
         var _loc3_:String = _loc1_;
         switch(_loc3_)
         {
            case "2easy":
               §§push(0);
               break;
            case "2medium":
               §§push(1);
               break;
            case "2hard":
               §§push(2);
               break;
            default:
               switch(_loc3_)
               {
                  case "1easy":
                     §§push(3);
                     break;
                  case "1medium":
                     §§push(4);
                     break;
                  case "1hard":
                     §§push(5);
                     break;
                  case "4easy":
                     §§push(6);
                     break;
                  case "4medium":
                     §§push(7);
                     break;
                  case "4hard":
                     §§push(8);
                     break;
                  case "12easy":
                     §§push(9);
                     break;
                  case "12medium":
                     §§push(10);
                     break;
                  case "12hard":
                     §§push(11);
                     break;
                  case "3easy":
                     §§push(12);
                     break;
                  case "3medium":
                     §§push(13);
                     break;
                  case "3hard":
                     §§push(14);
                     break;
                  case "6easy":
                     §§push(15);
                     break;
                  case "6medium":
                     §§push(16);
                     break;
                  case "6hard":
                     §§push(17);
                     break;
                  case "5easy":
                     §§push(18);
                     break;
                  case "5medium":
                     §§push(19);
                     break;
                  case "5hard":
                     §§push(20);
                     break;
                  case "9easy":
                     §§push(21);
                     break;
                  case "9medium":
                     §§push(22);
                     break;
                  case "9hard":
                     §§push(23);
                     break;
                  case "7easy":
                     §§push(24);
                     break;
                  case "7medium":
                     §§push(25);
                     break;
                  case "7hard":
                     §§push(26);
                     break;
                  case "8easy":
                     §§push(27);
                     break;
                  case "8medium":
                     §§push(28);
                     break;
                  case "8hard":
                     §§push(29);
                     break;
                  case "11easy":
                     §§push(30);
                     break;
                  case "11medium":
                     §§push(31);
                     break;
                  case "11hard":
                     §§push(32);
                     break;
                  case "13easy":
                     §§push(33);
                     break;
                  case "13medium":
                     §§push(34);
                     break;
                  case "13hard":
                     §§push(35);
                     break;
                  case "10easy":
                     §§push(36);
                     break;
                  case "10medium":
                     §§push(37);
                     break;
                  case "10hard":
                     §§push(38);
                     break;
                  case "14easy":
                     §§push(39);
                     break;
                  case "14medium":
                     §§push(40);
                     break;
                  case "14hard":
                     §§push(41);
                     break;
                  case "15easy":
                     §§push(42);
                     break;
                  case "15medium":
                     §§push(43);
                     break;
                  case "15hard":
                     §§push(44);
                     break;
                  case "16easy":
                     §§push(45);
                     break;
                  case "16medium":
                     §§push(46);
                     break;
                  case "16hard":
                     §§push(47);
                     break;
                  default:
                     §§push(48);
               }
         }
         switch(§§pop())
         {
            case 0:
               _loc2_ = "259";
               break;
            case 1:
               _loc2_ = "260";
               break;
            case 2:
               _loc2_ = "261";
               break;
            case 3:
               _loc2_ = "268";
               break;
            case 4:
               _loc2_ = "269";
               break;
            case 5:
               _loc2_ = "270";
               break;
            case 6:
               _loc2_ = "271";
               break;
            case 7:
               _loc2_ = "272";
               break;
            case 8:
               _loc2_ = "273";
               break;
            case 9:
               _loc2_ = "274";
               break;
            case 10:
               _loc2_ = "275";
               break;
            case 11:
               _loc2_ = "276";
               break;
            case 12:
               _loc2_ = "280";
               break;
            case 13:
               _loc2_ = "281";
               break;
            case 14:
               _loc2_ = "282";
               break;
            case 15:
               _loc2_ = "283";
               break;
            case 16:
               _loc2_ = "284";
               break;
            case 17:
               _loc2_ = "285";
               break;
            case 18:
               _loc2_ = "241";
               break;
            case 19:
               _loc2_ = "242";
               break;
            case 20:
               _loc2_ = "243";
               break;
            case 21:
               _loc2_ = "244";
               break;
            case 22:
               _loc2_ = "245";
               break;
            case 23:
               _loc2_ = "246";
               break;
            case 24:
               _loc2_ = "247";
               break;
            case 25:
               _loc2_ = "248";
               break;
            case 26:
               _loc2_ = "249";
               break;
            case 27:
               _loc2_ = "238";
               break;
            case 28:
               _loc2_ = "239";
               break;
            case 29:
               _loc2_ = "240";
               break;
            case 30:
               _loc2_ = "250";
               break;
            case 31:
               _loc2_ = "251";
               break;
            case 32:
               _loc2_ = "252";
               break;
            case 33:
               _loc2_ = "253";
               break;
            case 34:
               _loc2_ = "254";
               break;
            case 35:
               _loc2_ = "255";
               break;
            case 36:
               _loc2_ = "256";
               break;
            case 37:
               _loc2_ = "257";
               break;
            case 38:
               _loc2_ = "258";
               break;
            case 39:
               _loc2_ = "277";
               break;
            case 40:
               _loc2_ = "278";
               break;
            case 41:
               _loc2_ = "279";
               break;
            case 42:
               _loc2_ = "262";
               break;
            case 43:
               _loc2_ = "263";
               break;
            case 44:
               _loc2_ = "264";
               break;
            case 45:
               _loc2_ = "265";
               break;
            case 46:
               _loc2_ = "266";
               break;
            case 47:
               _loc2_ = "267";
         }
         return _loc2_;
      }
      
      public function initItems() : *
      {
         this.NK_Ids = new Object();
         this.NK_Ids["544"] = "track5";
         this.NK_Ids["c6e9a85777c4a4ca"] = "track6";
         this.NK_Ids["542"] = "track7";
         this.NK_Ids["551"] = "track8";
         this.NK_Ids["558"] = "track9";
         this.NK_Ids["557"] = "track10";
         this.NK_Ids["554"] = "track11";
         this.NK_Ids["527c96682675e244"] = "track12";
         this.NK_Ids["553"] = "track13";
         this.NK_Ids["546"] = "doublecash";
         this.NK_Ids["559"] = "maxrank";
         this.NK_Ids["560"] = "trackpack";
         this.NK_Ids["552"] = "healthybananas";
         this.NK_Ids["555"] = "monkeytycoon";
         this.NK_Ids["545"] = "digitalamplify";
         this.NK_Ids["548"] = "dreadnaught";
         this.NK_Ids["543"] = "crystalball";
         this.NK_Ids["550"] = "fragbombs";
         this.NK_Ids["549"] = "explosivedart";
         this.NK_Ids["547"] = "doublerang";
         this.NK_Ids["556"] = "morelives";
         this.NK_Ids["541"] = "morecash";
         this.NK_Ids["540"] = "everything";
         this.NK_Items = new Object();
         this.NK_Items["track5"] = 0;
         this.NK_Items["track6"] = 0;
         this.NK_Items["track7"] = 0;
         this.NK_Items["track8"] = 0;
         this.NK_Items["track9"] = 0;
         this.NK_Items["track10"] = 0;
         this.NK_Items["track11"] = 0;
         this.NK_Items["track12"] = 0;
         this.NK_Items["track13"] = 0;
         this.NK_Items["doublecash"] = 0;
         this.NK_Items["maxrank"] = 0;
         this.NK_Items["trackpack"] = 0;
         this.NK_Items["doublerang"] = 0;
         this.NK_Items["explosivedart"] = 0;
         this.NK_Items["fragbombs"] = 0;
         this.NK_Items["crystalball"] = 0;
         this.NK_Items["dreadnaught"] = 0;
         this.NK_Items["digitalamplify"] = 0;
         this.NK_Items["monkeytycoon"] = 0;
         this.NK_Items["healthybananas"] = 0;
         this.NK_Items["everything"] = 0;
         this.hasBooster = false;
         this.premiumItems = new Object();
         this.premiumItems["doublerang"] = 0;
         this.premiumItems["explosivedart"] = 0;
         this.premiumItems["fragbombs"] = 0;
         this.premiumItems["crystalball"] = 0;
         this.premiumItems["dreadnaught"] = 0;
         this.premiumItems["digitalamplify"] = 0;
         this.premiumItems["monkeytycoon"] = 0;
         this.premiumItems["healthybananas"] = 0;
         this.SELL_RATE = 0.8;
         this.getMoney = 1;
         this.RANGE_BEACON = 120;
         this.RANGE_WIZARD = 120;
      }
      
      public function showStore(param1:Event) : *
      {
         MyNK.ey.store.showStore();
      }
      
      public function storeItems(param1:Array) : *
      {
         var _loc2_:int = 0;
         while(_loc2_ < param1.length)
         {
            _loc2_++;
         }
      }
      
      public function showItemStore(param1:String) : *
      {
         var _loc2_:String = null;
         var _loc3_:int = 0;
         if(param1.indexOf("track") != -1)
         {
            if(param1 != "trackpack")
            {
               _loc3_ = int(parseInt(param1.substring(5)));
               this.trackPreviewmc.gotoAndStop(_loc3_);
               this.trackPreviewmc.visible = true;
            }
         }
         for(_loc2_ in this.NK_Ids)
         {
            if(this.NK_Ids[_loc2_] == param1)
            {
               if(param1 == "morelives" || param1 == "morecash")
               {
                  MyNK.ey.store.showItem(_loc2_);
                  break;
               }
               MyNK.ey.store.showItem(_loc2_);
               break;
            }
         }
      }
      
      public function storeHide(param1:Object) : *
      {
         this.trackPreviewmc.visible = false;
      }
      
      public function newItemHandler(param1:Object) : *
      {
         if(this.NK_Ids[param1.payload.id] == "morecash")
         {
            this.money.value += 10000 * param1.payload.quantity;
         }
         else if(this.NK_Ids[param1.payload.id] == "morelives")
         {
            this.lives.value += 200 * param1.payload.quantity;
         }
         else
         {
            this.oldItemHandler(param1);
         }
         this.UpdateMoney();
      }
      
      public function oldItemHandler(param1:Object) : *
      {
         var _loc3_:int = 0;
         var _loc4_:* = undefined;
         var _loc2_:String = this.NK_Ids[param1.payload.id];
         this.NK_Items[_loc2_] = 1;
         this.activateMochiBooster(_loc2_);
         if(_loc2_ == "monkeytycoon")
         {
            this.SELL_RATE = 1;
         }
         if(_loc2_ == "doublecash")
         {
            if(this.ingame)
            {
               this.getMoney = 2;
            }
            this.hasBooster = true;
            this.chooseDiffBox.updateOptions();
         }
         if(_loc2_ == "maxrank")
         {
            if(this.userProfile.data.userRank < 35)
            {
               _loc3_ = 0;
               while(_loc3_ < 34)
               {
                  this.userProfile.data.towerUnlocks[_loc3_] = 1;
                  _loc3_++;
               }
               this.userProfile.data.userRank = 34;
               this.userProfile.data.experience = this.XP_NEEDED[33];
               _loc4_ = new Object();
               _loc4_.rank = this.userProfile.data.userRank;
               _loc4_.xp = this.userProfile.data.experience;
               if(MyNK.ey.user.isLoggedIn())
               {
                  MyNK.ey.user.data.xp = _loc4_.xp;
                  MyNK.ey.user.data.level = _loc4_.rank;
                  MyNK.ey.user.saveData(true);
               }
               this.checkForTowerUnlocks();
            }
            this.chooseDiffBox.updateOptions();
            this.collectUnlockBox.visible = false;
            this.userProfile.flush();
         }
         if(_loc2_ == "trackpack")
         {
            this.NK_Items["track5"] = 1;
            this.NK_Items["track6"] = 1;
            this.NK_Items["track7"] = 1;
            this.NK_Items["track8"] = 1;
            this.NK_Items["track9"] = 1;
            this.NK_Items["track10"] = 1;
            this.NK_Items["track11"] = 1;
            this.NK_Items["track12"] = 1;
            this.NK_Items["track13"] = 1;
         }
         if(_loc2_ == "everything")
         {
            this.NK_Items["doublecash"] = 1;
            this.NK_Items["maxrank"] = 1;
            this.NK_Items["doublerang"] = 1;
            this.NK_Items["explosivedart"] = 1;
            this.NK_Items["fragbombs"] = 1;
            this.NK_Items["crystalball"] = 1;
            this.NK_Items["dreadnaught"] = 1;
            this.NK_Items["digitalamplify"] = 1;
            this.NK_Items["monkeytycoon"] = 1;
            this.NK_Items["healthybananas"] = 1;
            this.activateMochiBooster("doublerang");
            this.activateMochiBooster("explosivedart");
            this.activateMochiBooster("dreadnaught");
            this.activateMochiBooster("fragbombs");
            this.activateMochiBooster("crystalball");
            this.activateMochiBooster("digitalamplify");
            this.activateMochiBooster("monkeytycoon");
            this.activateMochiBooster("healthybananas");
            if(this.userProfile.data.userRank < 35)
            {
               _loc3_ = 0;
               while(_loc3_ < 34)
               {
                  this.userProfile.data.towerUnlocks[_loc3_] = 1;
                  _loc3_++;
               }
               this.userProfile.data.userRank = 34;
               this.userProfile.data.experience = this.XP_NEEDED[33];
               _loc4_ = new Object();
               _loc4_.rank = this.userProfile.data.userRank;
               _loc4_.xp = this.userProfile.data.experience;
               if(MyNK.ey.user.isLoggedIn())
               {
                  MyNK.ey.user.data.xp = _loc4_.xp;
                  MyNK.ey.user.data.level = _loc4_.rank;
                  MyNK.ey.user.saveData(true);
               }
               this.checkForTowerUnlocks();
            }
            this.chooseDiffBox.updateOptions();
            this.collectUnlockBox.visible = false;
            this.userProfile.flush();
         }
         this.mainmenu.premiumtab.doButtonUnlocks();
         this.mainmenu.extrastab.doButtonUnlocks();
         if(this.toweroptions)
         {
            this.toweroptions.Refresh();
         }
      }
      
      public function clickedBoosterAd(param1:int) : *
      {
         var _loc2_:String = "doublecash";
         switch(param1)
         {
            case 1:
               _loc2_ = "doublecash";
               break;
            case 2:
               _loc2_ = "doublerang";
               break;
            case 3:
               _loc2_ = "explosivedart";
               break;
            case 4:
               _loc2_ = "crystalball";
               break;
            case 5:
               _loc2_ = "dreadnaught";
               break;
            case 6:
               _loc2_ = "digitalamplify";
               break;
            case 7:
               _loc2_ = "monkeytycoon";
               break;
            case 8:
               _loc2_ = "healthynanas";
         }
         this.showItemStore(_loc2_);
         this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/clickbooster/" + _loc2_);
      }
      
      public function activateMochiBooster(param1:String) : *
      {
         var _loc2_:Tower = null;
         if(param1 != "fragbombs")
         {
            this.hasBooster = true;
         }
         this.premiumItems[param1] = 1;
         var _loc3_:String = param1;
         switch(_loc3_)
         {
            case "monkeytycoon":
               §§push(0);
               break;
            case "digitalamplify":
               §§push(1);
               break;
            default:
               if("crystalball" === _loc3_)
               {
                  §§push(2);
                  break;
               }
               §§push(3);
         }
         switch(§§pop())
         {
            case 0:
               this.SELL_RATE = 1;
               break;
            case 1:
               this.RANGE_BEACON = 250;
               for each(_loc2_ in this.towerlist)
               {
                  if(_loc2_.type == "beacon")
                  {
                     _loc2_.attackRadius = this.RANGE_BEACON;
                     if(_loc2_.upgradeNum)
                     {
                        _loc2_.attackRadius += 30;
                     }
                     _loc2_.CalcRadius();
                  }
               }
               break;
            case 2:
               this.RANGE_WIZARD = 180;
               for each(_loc2_ in this.towerlist)
               {
                  if(_loc2_.type == "wizard")
                  {
                     _loc2_.seeInvis = true;
                     _loc2_.attackRadius = this.RANGE_WIZARD;
                     _loc2_.CalcRadius();
                  }
               }
         }
      }
      
      public function deactivateMochiBooster(param1:String) : *
      {
         this.premiumItems[param1] = 0;
         var _loc2_:String = param1;
         switch(_loc2_)
         {
            case "monkeytycoon":
               §§push(0);
               break;
            case "digitalamplify":
               §§push(1);
               break;
            default:
               if("crystalball" === _loc2_)
               {
                  §§push(2);
                  break;
               }
               §§push(3);
         }
         switch(§§pop())
         {
            case 0:
               this.SELL_RATE = 0.8;
               break;
            case 1:
               this.RANGE_BEACON = 120;
               break;
            case 2:
               this.RANGE_WIZARD = 120;
         }
      }
      
      public function gotoNK(param1:MouseEvent) : *
      {
         this.tracker.trackPageview("/BTD4/gotoNK");
         var _loc2_:String = "http://www.ninjakiwi.com";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      public function calcUserRank() : *
      {
         var _loc1_:int = 0;
         while(_loc1_ < this.XP_NEEDED.length)
         {
            if(this.userProfile.data.experience < this.XP_NEEDED[_loc1_])
            {
               return _loc1_;
            }
            _loc1_++;
         }
      }
      
      public function saveGame() : *
      {
         var _loc1_:Array = null;
         var _loc2_:Tower = null;
         var _loc3_:Object = null;
         this.DeselectCurrent();
         if(MyNK.ey.user.isLoggedIn())
         {
            _loc1_ = new Array();
            for each(_loc2_ in this.towerlist)
            {
               _loc3_ = new Object();
               _loc3_.type = _loc2_.type;
               _loc3_.spentonme = _loc2_.spentonme;
               _loc3_.popcount = _loc2_.popcount;
               _loc3_.AImode = _loc2_.AImode;
               _loc3_.upgradeNum = _loc2_.upgradeNum;
               _loc3_.x = _loc2_.x;
               _loc3_.y = _loc2_.y;
               if(_loc2_.type == "mortar")
               {
                  _loc3_.aimx = _loc2_.mortaraim.x;
                  _loc3_.aimy = _loc2_.mortaraim.y;
               }
               if(_loc2_.type == "monkeyace")
               {
                  _loc3_.framenum = _loc2_.inner.currentFrame;
               }
               _loc1_.push(_loc3_);
            }
            this.savedGameObj = new Object();
            this.savedGameObj.curLevel = this.curLevel.value;
            this.savedGameObj.money = this.money.value;
            this.savedGameObj.trackNum = this.trackNum;
            this.savedGameObj.diff = this.diff;
            this.savedGameObj.lives = this.lives.value;
            this.savedGameObj.gameMode = this.gameMode;
            this.savedGameObj.towerdata = _loc1_;
            this.savedGameObj.doubleCash = this.doubleCash;
            MyNK.ey.user.data.stuff = this.savedGameObj;
            MyNK.ey.user.saveData(true);
            this.saveGameBox.gotoAndStop(2);
         }
         else
         {
            MyNK.ey.user.enforceLogin();
         }
      }
      
      public function saveOk(param1:Event) : *
      {
         if(this.saveGameBox)
         {
            if(this.saveGameBox.currentFrame == 2)
            {
               this.saveGameBox.gotoAndPlay(3);
            }
         }
      }
      
      public function loadSavedGame() : *
      {
         var _loc1_:Timer = null;
         if(this.savedGameObj)
         {
            this.setTrack(this.savedGameObj.trackNum);
            this.SetDiff(this.savedGameObj.diff);
            _loc1_ = new Timer(40,1);
            _loc1_.addEventListener(TimerEvent.TIMER_COMPLETE,this.continueLoadingSave);
            _loc1_.start();
            this.spinintro.visible = false;
            this.mainmenu.visible = false;
            this.chooseDiffBox.visible = false;
         }
      }
      
      private function continueLoadingSave(param1:Event) : *
      {
         var _loc4_:int = 0;
         this.Init();
         this.money.value = parseInt(this.savedGameObj.money);
         this.curLevel.value = this.savedGameObj.curLevel;
         this.lives.value = this.savedGameObj.lives;
         this.gameMode = this.savedGameObj.gameMode;
         this.doubleCash = this.savedGameObj.doubleCash;
         this.output.roundnum_txt.text = this.curLevel.value.toString() + " of " + this.max_level.toString();
         this.output.diff_txt.text = this.diff.toUpperCase();
         this.roundinfo_mc.money_txt.text = this.money.value.toString();
         this.roundinfo_mc.lives_txt.text = this.lives.value;
         this.toweroptions.upgrade_group.monkeystormbtn.cooldown_mc.gotoAndStop(1);
         var _loc2_:Array = this.savedGameObj.towerdata;
         var _loc3_:int = 0;
         while(_loc3_ < _loc2_.length)
         {
            this.currentTower = this.CreateNewTower(_loc2_[_loc3_].type,_loc2_[_loc3_].x,_loc2_[_loc3_].y,true);
            this.currentTower.popcount = _loc2_[_loc3_].popcount;
            this.currentTower.AImode = _loc2_[_loc3_].AImode;
            if(this.currentTower.type == "mortar")
            {
               this.currentTower.mortaraim.x = _loc2_[_loc3_].aimx;
               this.currentTower.mortaraim.y = _loc2_[_loc3_].aimy;
            }
            if(this.currentTower.type == "monkeyace")
            {
               this.currentTower.inner.gotoAndPlay(parseInt(_loc2_[_loc3_].framenum));
            }
            _loc4_ = 1;
            while(_loc4_ <= _loc2_[_loc3_].upgradeNum)
            {
               this.GetUpgrade(this.currentTower.type + _loc4_,true);
               _loc4_++;
            }
            _loc3_++;
         }
         this.DeselectCurrent();
         this.Output("Welcome back to Bloons� Tower Defense 4. When you saved, you had just finished round " + this.curLevel.value.toString());
         this.noMore = true;
         this.ingame = false;
         this.showStuff();
         this.sandboxui.visible = false;
      }
      
      public function clearOutStuff() : *
      {
         this.output.cancelbuybtn.visible = false;
         this.stormReady = false;
         this.haveCurTower = false;
         this.freeplaymode = false;
         this.mortarAim = false;
         this.timeLastBloon = getTimer();
         this.UpdateMedals();
         this.towerinfo.visible = false;
         this.showStuff();
         this.ClearAll();
         this.roundinfo_mc.lives_txt.text = this.lives.value;
         this.curLevel.value = 0;
         if(this.challenge != 4)
         {
            this.money.value = this.STARTING_MONEY;
            this.getMoney = 1;
            if(this.doubleCash)
            {
               this.getMoney = 2;
               this.money.value = this.STARTING_MONEY * 2;
            }
         }
         this.noMore = true;
         this.currentTool = "none";
         this.ingame = false;
         this.roundinfo_mc.lives_txt.text = this.lives.value;
         this.UpdateMoney();
      }
      
      public function fastForward(param1:Event) : *
      {
         if(!this.ff)
         {
            stage.frameRate = 70;
            this.ff = true;
            this.fastforwardbtn.gotoAndStop(3);
         }
         else
         {
            stage.frameRate = 35;
            this.ff = false;
            this.fastforwardbtn.gotoAndStop(1);
         }
      }
      
      public function doRightMouse(param1:Event) : *
      {
         this.DeselectCurrent();
      }
      
      public function viewLeaderboardClick(param1:Event) : *
      {
         if(this.gameMode == "apopalypsemode" || this.gameMode == "sandboxmode")
         {
            return;
         }
         var _loc2_:String = this.getBoardId();
         MyNK.ey.user.showLeaderboard(_loc2_);
      }
      
      public function Init() : *
      {
         var _loc2_:int = 0;
         var _loc3_:* = undefined;
         var _loc4_:* = undefined;
         this.output.sndbtn.addEventListener(MouseEvent.CLICK,this.sndToggle);
         this.output.musbtn.addEventListener(MouseEvent.CLICK,this.musToggle);
         this.output.leaderboardBtn.addEventListener(MouseEvent.CLICK,this.viewLeaderboardClick);
         this.fastforwardbtn.addEventListener(MouseEvent.CLICK,this.fastForward);
         this.storeBtn.addEventListener(MouseEvent.CLICK,this.showStore);
         stage.addEventListener(Event.MOUSE_LEAVE,this.doRightMouse);
         this.output.rbe_txt.text = "0";
         this.userProfile = SharedObject.getLocal("btd4");
         this.hasStorm = false;
         this.output.myrank_mc.play();
         if(this.userProfile.data.userRank)
         {
            this.output.myrank_txt.text = this.userProfile.data.userRank;
            this.doXPBar();
         }
         else
         {
            this.output.myrank_txt.text = "1";
            this.output.xpbar.scaleX = 0;
         }
         this.tracks = new Array();
         this.clearOutStuff();
         addEventListener(Event.ENTER_FRAME,this.EnterFrame);
         stage.addEventListener(KeyboardEvent.KEY_DOWN,this.ResolveInput);
         this.hitarea.addEventListener(MouseEvent.MOUSE_DOWN,this.OnClick);
         if(!this.userProfile.data.towerUnlocks[-1])
         {
            this.userProfile.data.towerUnlocks[-1] = 1;
            this.doTowerUnlock(-1,true);
         }
         if(!this.userProfile.data.towerUnlocks[-2])
         {
            this.userProfile.data.towerUnlocks[-2] = 1;
            this.doTowerUnlock(-2,true);
         }
         this.checkForTowerUnlocks();
         this.toweroptions.upgrade_group.monkeystormbtn.stormcost_txt.text = this.GetPrice(this.COST_MONKEYSTORM);
         this.startrnd_btn.addEventListener(MouseEvent.MOUSE_DOWN,this.clickStartBtn);
         this.savegame_btn.addEventListener(MouseEvent.MOUSE_DOWN,this.clickSaveBtn);
         this.endgamebtn.addEventListener(MouseEvent.MOUSE_DOWN,this.clickEndgameBtn);
         this.output.cancelbuybtn.addEventListener(MouseEvent.MOUSE_DOWN,this.deselectBuy);
         this.toweroptions.upgrade_group.upgrade1.buttonMode = true;
         this.toweroptions.upgrade_group.upgrade2.buttonMode = true;
         this.toweroptions.upgrade_group.upgrade3.buttonMode = true;
         this.toweroptions.upgrade_group.upgrade4.buttonMode = true;
         this.toweroptions.upgrade_group.monkeystormbtn.buttonMode = true;
         this.toweroptions.upgrade_group.upgrade1.addEventListener(MouseEvent.MOUSE_DOWN,this.clickUpgradeBtn);
         this.toweroptions.upgrade_group.upgrade2.addEventListener(MouseEvent.MOUSE_DOWN,this.clickUpgradeBtn);
         this.toweroptions.upgrade_group.upgrade3.addEventListener(MouseEvent.MOUSE_DOWN,this.clickUpgradeBtn);
         this.toweroptions.upgrade_group.upgrade4.addEventListener(MouseEvent.MOUSE_DOWN,this.clickUpgradeBtn);
         this.toweroptions.upgrade_group.monkeystormbtn.addEventListener(MouseEvent.MOUSE_DOWN,this.clickMonkeyStorm);
         this.moremoneybtn.addEventListener(MouseEvent.CLICK,this.clickMoreMoney);
         this.output.roundnum_txt.text = "";
         var _loc1_:int = 0;
         _loc2_ = 0;
         while(_loc2_ < this.playarea.numChildren)
         {
            _loc3_ = this.playarea.getChildAt(_loc2_);
            if(_loc3_ is MovieClip)
            {
               if(_loc3_ is EntryPoint || _loc3_.name == "Exit")
               {
                  _loc3_.used = false;
               }
               else
               {
                  _loc3_.done = false;
               }
            }
            _loc2_++;
         }
         while(this.buildTrack())
         {
            this.verifyTrack(this.tracks[_loc1_]);
            _loc1_++;
         }
         _loc2_ = 0;
         while(_loc2_ < this.pathhitmc.numChildren)
         {
            _loc4_ = this.pathhitmc.getChildAt(_loc2_);
            if(_loc4_ is Pathhit)
            {
               _loc4_.visible = false;
            }
            _loc2_++;
         }
         this.runSlow = false;
         this.levelHints = new Array();
         if(this.challenge != 4)
         {
            this.levelsArray = new Array();
            this.BuildLevels();
         }
         this.BuildLevelHints();
         if(!this.challenge)
         {
            if(this.diff == "easy")
            {
               this.lives.value = this.MAX_LIVES_EASY;
               this.costmult = this.COST_MULT_EASY;
            }
            if(this.diff == "medium")
            {
               this.lives.value = this.MAX_LIVES_MEDIUM;
               this.costmult = this.COST_MULT_MED;
            }
            if(this.diff == "hard")
            {
               this.lives.value = this.MAX_LIVES_HARD;
               this.costmult = this.COST_MULT_HARD;
            }
         }
         this.towerlist = new Array();
         this.bulletlist = new Array();
         this.bloons = new Array();
         this.SetUpSound();
         this.bloonBitmap = new Bitmap();
         this.viewPort = new Rectangle(0,0,540,540);
         this.bloonBitmap.bitmapData = new BitmapData(540,540,true,0);
         this.bloonholder.addChild(this.bloonBitmap);
         if(this.gameMode == "sandboxmode")
         {
            this.lives.value = 100000;
            this.money.value = 1000000;
            this.UpdateMoney();
            this.roundinfo_mc.lives_txt.text = this.lives.value;
            this.levelsArray[0] = new Array();
            this.StartLevel();
         }
         if(this.gameMode == "apopalypsemode")
         {
            this.apopWave = 1;
            this.levelsArray[0] = new Array();
            this.ABSTL(50,1,1);
         }
         _loc2_ = 1;
         while(_loc2_ <= 75)
         {
            _loc2_++;
         }
      }
      
      public function clickDartlingBtn(param1:Event) : *
      {
      }
      
      public function clickMoreMoney(param1:Event) : *
      {
      }
      
      public function deselectBuy(param1:MouseEvent) : *
      {
         this.DeselectCurrent();
      }
      
      public function clickEndgameBtn(param1:MouseEvent) : *
      {
         this.areyousure.gotoAndPlay("active_");
         var _loc2_:* = new Object();
         _loc2_.rank = this.userProfile.data.userRank;
         _loc2_.xp = this.userProfile.data.experience;
         if(MyNK.ey.user.isLoggedIn())
         {
            MyNK.ey.user.data.xp = _loc2_.xp;
            MyNK.ey.user.data.level = _loc2_.rank;
            MyNK.ey.user.saveData(true);
         }
      }
      
      public function yesimsure() : *
      {
         this.clearOutStuff();
         this.EndLevel();
         this.submitRank();
         this.mainmenu.visible = true;
         this.spinintro.visible = true;
         this.spinintro.gotoAndStop("end");
         this.spinintro.updateBits();
         gotoAndPlay("main");
      }
      
      public function endLoseGame() : *
      {
         this.clearOutStuff();
         this.mainmenu.visible = true;
         gotoAndPlay("main");
      }
      
      public function clickStartBtn(param1:MouseEvent) : *
      {
         this.StartLevel();
      }
      
      public function clickSaveBtn(param1:Event) : *
      {
         if(MyNK.ey.user.isLoggedIn())
         {
            this.saveGame();
         }
      }
      
      public function rolloverTowerBtn(param1:Event) : *
      {
         var _loc2_:* = param1.target.name;
         switch(_loc2_)
         {
            case "darttowerbtn":
               §§push(0);
               break;
            case "planetowerbtn":
               §§push(1);
               break;
            case "shiptowerbtn":
               §§push(2);
               break;
            case "tacktowerbtn":
               §§push(3);
               break;
            case "icetowerbtn":
               §§push(4);
               break;
            case "bombtowerbtn":
               §§push(5);
               break;
            case "mortartowerbtn":
               §§push(6);
               break;
            case "wizardtowerbtn":
               §§push(7);
               break;
            case "spikesbtn":
               §§push(8);
               break;
            case "gluebtn":
               §§push(9);
               break;
            case "boomerangbtn":
               §§push(10);
               break;
            case "supermonkeybtn":
               §§push(11);
               break;
            case "pineapplebtn":
               §§push(12);
               break;
            case "spikeopultbtn":
               §§push(13);
               break;
            case "beaconbtn":
               §§push(14);
               break;
            case "moneytowerbtn":
               §§push(15);
               break;
            case "gluetowerbtn":
               §§push(16);
               break;
            case "dartlingtowerbtn":
               §§push(17);
               break;
            default:
               if("spikefactorybtn" === _loc2_)
               {
                  §§push(18);
                  break;
               }
               §§push(19);
         }
         switch(§§pop())
         {
            case 0:
               this.ShowTowerInfo("dart");
               break;
            case 1:
               this.ShowTowerInfo("monkeyace");
               break;
            case 2:
               this.ShowTowerInfo("ship");
               break;
            case 3:
               this.ShowTowerInfo("tack");
               break;
            case 4:
               this.ShowTowerInfo("ice");
               break;
            case 5:
               this.ShowTowerInfo("bomb");
               break;
            case 6:
               this.ShowTowerInfo("mortar");
               break;
            case 7:
               this.ShowTowerInfo("wizard");
               break;
            case 8:
               this.ShowTowerInfo("spikes");
               break;
            case 9:
               this.ShowTowerInfo("glue");
               break;
            case 10:
               this.ShowTowerInfo("boomerang");
               break;
            case 11:
               this.ShowTowerInfo("super");
               break;
            case 12:
               this.ShowTowerInfo("pineapple");
               break;
            case 13:
               this.ShowTowerInfo("spikeopult");
               break;
            case 14:
               this.ShowTowerInfo("beacon");
               break;
            case 15:
               this.ShowTowerInfo("money");
               break;
            case 16:
               this.ShowTowerInfo("gluetower");
               break;
            case 17:
               this.ShowTowerInfo("dartlinggun");
               break;
            case 18:
               this.ShowTowerInfo("spikefactory");
         }
      }
      
      public function rolloffTowerBtn(param1:Event) : *
      {
         this.HideTowerInfo();
      }
      
      public function clickTowerBtn(param1:Event) : *
      {
         var _loc2_:* = param1.currentTarget.name;
         switch(_loc2_)
         {
            case "darttowerbtn":
               §§push(0);
               break;
            case "planetowerbtn":
               §§push(1);
               break;
            case "shiptowerbtn":
               §§push(2);
               break;
            case "wizardtowerbtn":
               §§push(3);
               break;
            case "tacktowerbtn":
               §§push(4);
               break;
            case "icetowerbtn":
               §§push(5);
               break;
            case "bombtowerbtn":
               §§push(6);
               break;
            case "mortartowerbtn":
               §§push(7);
               break;
            case "spikesbtn":
               §§push(8);
               break;
            case "gluebtn":
               §§push(9);
               break;
            case "boomerangbtn":
               §§push(10);
               break;
            case "supermonkeybtn":
               §§push(11);
               break;
            case "pineapplebtn":
               §§push(12);
               break;
            case "spikeopultbtn":
               §§push(13);
               break;
            case "beaconbtn":
               §§push(14);
               break;
            case "moneytowerbtn":
               §§push(15);
               break;
            case "gluetowerbtn":
               §§push(16);
               break;
            case "dartlingtowerbtn":
               §§push(17);
               break;
            default:
               if("spikefactorybtn" === _loc2_)
               {
                  §§push(18);
                  break;
               }
               §§push(19);
         }
         switch(§§pop())
         {
            case 0:
               this.SetCurrentTool("dart");
               break;
            case 1:
               this.SetCurrentTool("monkeyace");
               break;
            case 2:
               this.SetCurrentTool("ship");
               break;
            case 3:
               this.SetCurrentTool("wizard");
               break;
            case 4:
               this.SetCurrentTool("tack");
               break;
            case 5:
               this.SetCurrentTool("ice");
               break;
            case 6:
               this.SetCurrentTool("bomb");
               break;
            case 7:
               this.SetCurrentTool("mortar");
               break;
            case 8:
               this.SetCurrentTool("spikes");
               break;
            case 9:
               this.SetCurrentTool("glue");
               break;
            case 10:
               this.SetCurrentTool("boomerang");
               break;
            case 11:
               this.SetCurrentTool("super");
               break;
            case 12:
               this.SetCurrentTool("pineapple");
               break;
            case 13:
               this.SetCurrentTool("spikeopult");
               break;
            case 14:
               this.SetCurrentTool("beacon");
               break;
            case 15:
               this.SetCurrentTool("money");
               break;
            case 16:
               this.SetCurrentTool("gluetower");
               break;
            case 17:
               this.SetCurrentTool("dartlinggun");
               break;
            case 18:
               this.SetCurrentTool("spikefactory");
         }
      }
      
      public function clickMonkeyStorm(param1:Event) : *
      {
         if(this.stormReady)
         {
            this.callMonkeyStorm();
         }
      }
      
      public function clickUpgradeBtn(param1:MouseEvent) : *
      {
         var _loc2_:int = this.currentTower.type.length;
         this.toweroptions.Refresh();
         var _loc3_:String = param1.target.parent.upgrade.substr(_loc2_,1);
         if(this.hasStorm && this.currentTower.type == "beacon" && _loc3_ == 4)
         {
            this.Output("You can only ever have 1 Super Monkey Storm Beacon.");
            return;
         }
         if(this.currentTower.upgradeNum >= _loc3_)
         {
            return;
         }
         if(this.CanAfford(param1.target.parent.upgrade))
         {
            this.GetUpgrade(param1.target.parent.upgrade);
            this.toweroptions.Refresh();
         }
      }
      
      public function UpdateMedals() : *
      {
         var _loc1_:int = 1;
         while(_loc1_ < 5)
         {
            if(!this.userProfile.data["bronze" + _loc1_] && !this.userProfile.data["silver" + _loc1_] && !this.userProfile.data["gold" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(1);
            }
            if(this.userProfile.data["bronze" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(2);
            }
            if(this.userProfile.data["silver" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(3);
            }
            if(this.userProfile.data["gold" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(4);
            }
            _loc1_++;
         }
         _loc1_ = 6;
         while(_loc1_ < 13)
         {
            if(!this.userProfile.data["bronze" + _loc1_] && !this.userProfile.data["silver" + _loc1_] && !this.userProfile.data["gold" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(1);
            }
            if(this.userProfile.data["bronze" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(2);
            }
            if(this.userProfile.data["silver" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(3);
            }
            if(this.userProfile.data["gold" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(4);
            }
            _loc1_ += 6;
         }
         _loc1_ = 14;
         while(_loc1_ < 17)
         {
            if(!this.userProfile.data["bronze" + _loc1_] && !this.userProfile.data["silver" + _loc1_] && !this.userProfile.data["gold" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(1);
            }
            if(this.userProfile.data["bronze" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(2);
            }
            if(this.userProfile.data["silver" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(3);
            }
            if(this.userProfile.data["gold" + _loc1_])
            {
               this.mainmenu.normaltab["medal" + _loc1_].gotoAndStop(4);
            }
            _loc1_++;
         }
         _loc1_ = 5;
         while(_loc1_ < 14)
         {
            if(!(_loc1_ == 6 || _loc1_ == 12))
            {
               if(!this.userProfile.data["bronze" + _loc1_] && !this.userProfile.data["silver" + _loc1_] && !this.userProfile.data["gold" + _loc1_])
               {
                  this.mainmenu.premiumtab["medal" + _loc1_].gotoAndStop(1);
               }
               if(this.userProfile.data["bronze" + _loc1_])
               {
                  this.mainmenu.premiumtab["medal" + _loc1_].gotoAndStop(2);
               }
               if(this.userProfile.data["silver" + _loc1_])
               {
                  this.mainmenu.premiumtab["medal" + _loc1_].gotoAndStop(3);
               }
               if(this.userProfile.data["gold" + _loc1_])
               {
                  this.mainmenu.premiumtab["medal" + _loc1_].gotoAndStop(4);
               }
            }
            _loc1_++;
         }
         _loc1_ = 1;
         while(_loc1_ < 5)
         {
            if(!this.userProfile.data["challenge" + _loc1_])
            {
               this.mainmenu.challengetab["medal" + _loc1_].visible = false;
            }
            else
            {
               this.mainmenu.challengetab["medal" + _loc1_].visible = true;
            }
            _loc1_++;
         }
      }
      
      public function SetDiff(param1:*) : *
      {
         this.diff = param1;
         if(this.diff == "easy")
         {
            this.lives.value = this.MAX_LIVES_EASY;
            this.costmult = this.COST_MULT_EASY;
            this.max_level = this.MAX_LEVEL_EASY;
            this.globSpeedMod = 0;
         }
         if(this.diff == "medium")
         {
            this.lives.value = this.MAX_LIVES_MEDIUM;
            this.max_level = this.MAX_LEVEL_MEDIUM;
            this.costmult = this.COST_MULT_MED;
            this.globSpeedMod = 0.1;
         }
         if(this.diff == "hard")
         {
            this.lives.value = this.MAX_LIVES_HARD;
            this.max_level = this.MAX_LEVEL_HARD;
            this.costmult = this.COST_MULT_HARD;
            this.globSpeedMod = 0.25;
         }
         this.roundinfo_mc.lives_txt.text = this.lives.value;
         this.output.diff_txt.text = this.diff.toUpperCase();
         this.output.roundnum_txt.text = "1 of " + this.max_level.toString();
      }
      
      public function setTrack(param1:*) : *
      {
         this.ClearAll();
         this.challenge = 0;
         this.trackNum = param1;
         this.playarea.gotoAndStop(param1);
         this.pathhitmc.gotoAndStop(param1);
      }
      
      public function setChallenge(param1:*) : *
      {
         var _loc2_:int = 0;
         this.ClearAll();
         this.challenge = param1;
         this.sandboxui.visible = false;
         this.startrnd_btn.visible = true;
         this.relockTowers();
         this.savegame_btn.visible = false;
         switch(this.challenge)
         {
            case 1:
               this.trackNum = 2;
               this.playarea.gotoAndStop(this.trackNum);
               this.pathhitmc.gotoAndStop(this.trackNum);
               this.SetDiff("medium");
               this.gameMode = "normalmode";
               this.Output("Challenge: Pass this track on medium difficulty using only Dart Monkeys and Super Monkeys. Good luck. Saves are disabled.");
               _loc2_ = 0;
               while(_loc2_ < 20)
               {
                  this.limitTowers[_loc2_] = 0;
                  _loc2_++;
               }
               this.limitTowers[2] = 1;
               this.limitTowers[16] = 1;
               this.limitTowers[6] = 1;
               this.limitTowers[9] = 1;
               this.limitTowers[12] = 1;
               break;
            case 2:
               this.trackNum = 6;
               this.playarea.gotoAndStop(this.trackNum);
               this.pathhitmc.gotoAndStop(this.trackNum);
               this.SetDiff("hard");
               this.gameMode = "normalmode";
               this.lives.value = 1;
               this.limitTowers = [1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1];
               this.Output("Challenge: Pass this track on hard difficulty without losing any lives. Good luck. Saves are disabled.");
               break;
            case 3:
               this.trackNum = 15;
               this.playarea.gotoAndStop(this.trackNum);
               this.pathhitmc.gotoAndStop(this.trackNum);
               this.SetDiff("easy");
               this.gameMode = "normalmode";
               _loc2_ = 0;
               while(_loc2_ < 20)
               {
                  this.limitTowers[_loc2_] = 0;
                  _loc2_++;
               }
               this.limitTowers[0] = 1;
               this.limitTowers[1] = 1;
               this.limitTowers[6] = 1;
               this.limitTowers[9] = 1;
               this.limitTowers[12] = 1;
               this.Output("Challenge: Pass this track on easy difficulty using only Dartling Guns and Spike Factories. Saves are disabled.");
               break;
            case 4:
               this.trackNum = 4;
               this.playarea.gotoAndStop(this.trackNum);
               this.pathhitmc.gotoAndStop(this.trackNum);
               this.SetDiff("medium");
               this.money.value = 50000;
               this.max_level = 1;
               this.gameMode = "normalmode";
               this.limitTowers = [1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1];
               this.levelsArray = new Array();
               this.ABSTL(50,13,1);
               this.Output("Challenge: Defeat a single wave of 50 MOABs with $50,000. Saves are disabled.");
         }
         this.checkForTowerUnlocks();
         Helpers.waitForSomething(200,this.Init);
      }
      
      public function OnClick(param1:MouseEvent) : *
      {
         var _loc2_:int = 0;
         var _loc3_:Number = NaN;
         var _loc4_:Number = NaN;
         var _loc5_:Number = NaN;
         var _loc6_:Number = NaN;
         if(param1.buttonDown == false && this.ingame)
         {
            this.DeselectCurrent();
         }
         if(mouseX > 540 || mouseY > 540)
         {
            return;
         }
         if(this.currentTool != "none")
         {
            if(this.towerplace.radiusmc.currentFrame == 1)
            {
               if(this.currentTool != "spikes" && this.currentTool != "glue" && this.currentTool != "pineapple")
               {
                  this.CreateNewTower(this.currentTool,mouseX,mouseY);
               }
               else
               {
                  _loc2_ = 0;
                  if(this.currentTool == "spikes")
                  {
                     _loc2_ = this.GetPrice(this.COST_SPIKES);
                  }
                  if(this.currentTool == "glue")
                  {
                     _loc2_ = this.GetPrice(this.COST_GLUE);
                  }
                  if(this.currentTool == "pineapple")
                  {
                     _loc2_ = this.GetPrice(this.COST_PINEAPPLE);
                  }
                  if(_loc2_ > this.money.value)
                  {
                     this.Output("not enough money.");
                     return;
                  }
                  this.money.value -= _loc2_;
                  this.UpdateMoney();
                  this.ShootBullet(null,null);
               }
            }
         }
         else if(this.haveCurTower)
         {
            if(this.currentTower.type == "mortar" && this.mortarAim)
            {
               this.currentTower.mortaraim.x = mouseX - this.currentTower.x;
               this.currentTower.mortaraim.y = mouseY - this.currentTower.y;
               _loc3_ = mouseX - this.currentTower.x;
               _loc4_ = mouseY - this.currentTower.y;
               _loc5_ = Math.sqrt(_loc3_ * _loc3_ + _loc4_ * _loc4_);
               _loc3_ /= _loc5_;
               _loc4_ /= _loc5_;
               _loc6_ = Math.atan(_loc4_ / _loc3_);
               _loc6_ = 180 / Math.PI * _loc6_;
               this.currentTower.inner.rotation = _loc6_ + 90;
               if(this.currentTower.inner.rotation > 90 && _loc4_ < 0)
               {
                  this.currentTower.inner.rotation -= 180;
               }
               else if(_loc3_ < 0)
               {
                  this.currentTower.inner.rotation -= 180;
               }
               this.currentTower.innerRotation = this.currentTower.inner.rotation;
               this.mortarAim = false;
            }
            else
            {
               this.DeselectCurrent();
            }
         }
         else
         {
            this.DeselectCurrent();
         }
      }
      
      public function ClearAll() : *
      {
         this.ClearBalloons();
         this.ClearBullets();
         this.numBloons = 0;
         this.ClearTowers();
      }
      
      public function hideStuff() : *
      {
         this.startrnd_btn.visible = false;
         this.savegame_btn.visible = false;
         this.storeBtn.visible = false;
      }
      
      public function showStuff() : *
      {
         this.startrnd_btn.visible = true;
         this.storeBtn.visible = true;
         if(!this.challenge)
         {
            this.savegame_btn.visible = true;
         }
      }
      
      public function StartLevel() : *
      {
         if(!this.noMore && this.numBloons == 0)
         {
            return;
         }
         this.timeLastBloon = getTimer();
         this.endRoundCount = 0;
         this.hideStuff();
         ++this.curLevel.value;
         this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/round" + this.curLevel.value);
         if(this.curLevel.value > 50)
         {
            this.globSpeedMod = (this.curLevel.value - 50) / 15;
            if(this.diff == "medium")
            {
               this.globSpeedMod += 0.1;
            }
            if(this.diff == "hard")
            {
               this.globSpeedMod += 0.25;
            }
         }
         this.output.roundnum_txt.text = this.curLevel.value.toString() + " of " + this.max_level.toString();
         this.output.diff_txt.text = this.diff.toUpperCase();
         this.ingame = true;
         this.noMore = false;
         this.counter = 0;
         this.numBloons = 0;
         this.bloonIndex = 0;
         this.bloonsSpawned = 0;
         this.output.rbe_txt.text = this.getTotalRBE(this.curLevel.value);
         this.bloonInterval = 20 - Math.floor(this.curLevel.value / 3);
         if(this.bloonInterval < 7)
         {
            this.bloonInterval = Math.ceil(7 - this.curLevel.value / 20);
         }
         if(this.hasStorm && this.toweroptions.upgrade_group.monkeystormbtn.cooldown_mc.currentFrame != 1)
         {
            this.toweroptions.upgrade_group.monkeystormbtn.cooldown_mc.play();
         }
      }
      
      internal function EnterFrame(param1:Event) : *
      {
         var _loc2_:Boolean = false;
         var _loc3_:Tower = null;
         var _loc4_:int = 0;
         var _loc5_:* = undefined;
         this.poppedThisFrame = 0;
         this.mortaraim_mc.visible = this.mortarAim;
         if(this.haveCurTower == true)
         {
            if(this.currentTower.type == "mortar" && this.mortarAim)
            {
               this.mortaraim_mc.x = mouseX;
               this.mortaraim_mc.y = mouseY;
            }
            this.EnableOptions();
         }
         else
         {
            this.DisableOptions();
         }
         if(this.currentTool != "none")
         {
            this.towerplace.x = mouseX;
            this.towerplace.y = mouseY;
            _loc2_ = false;
            if(mouseX > 540)
            {
               _loc2_ = true;
            }
            if(this.currentTool != "monkeyace")
            {
               for each(_loc3_ in this.towerlist)
               {
                  if(_loc3_.type == "monkeyace")
                  {
                     continue;
                  }
                  if(_loc3_.hitbit.hitTestObject(this.towerplace.hitbit))
                  {
                     this.towerplace.radiusmc.gotoAndStop(2);
                     _loc2_ = true;
                     break;
                  }
               }
               if(this.currentTool != "spikes" && this.currentTool != "glue" && this.currentTool != "pineapple")
               {
                  _loc4_ = 0;
                  while(_loc4_ < this.pathhitmc.numChildren)
                  {
                     _loc5_ = this.pathhitmc.getChildAt(_loc4_);
                     if(this.currentTool != "ship")
                     {
                        if(_loc5_ is Pathhit || _loc5_ is Waterhit)
                        {
                           if(_loc5_.hitTestObject(this.towerplace.hitbit))
                           {
                              this.towerplace.radiusmc.gotoAndStop(2);
                              break;
                           }
                           if(!_loc2_)
                           {
                              this.towerplace.radiusmc.gotoAndStop(1);
                           }
                        }
                     }
                     else if(_loc5_ is Waterhit)
                     {
                        if(Boolean(_loc5_.hitTestObject(this.towerplace.hitbit)) && !_loc2_)
                        {
                           this.towerplace.radiusmc.gotoAndStop(1);
                           break;
                        }
                        this.towerplace.radiusmc.gotoAndStop(2);
                     }
                     else
                     {
                        this.towerplace.radiusmc.gotoAndStop(2);
                     }
                     _loc4_++;
                  }
               }
               else
               {
                  _loc4_ = 0;
                  while(_loc4_ < this.pathhitmc.numChildren)
                  {
                     _loc5_ = this.pathhitmc.getChildAt(_loc4_);
                     if(_loc5_ is Pathhit)
                     {
                        if(_loc5_.hitTestObject(this.towerplace.hitbit))
                        {
                           if(!_loc2_)
                           {
                              this.towerplace.radiusmc.gotoAndStop(1);
                              break;
                           }
                        }
                        else
                        {
                           this.towerplace.radiusmc.gotoAndStop(2);
                        }
                     }
                     _loc4_++;
                  }
               }
            }
            else
            {
               this.towerplace.radiusmc.gotoAndStop(1);
            }
         }
         else
         {
            this.towerplace.x = 1500;
            this.towerplace.y = 1500;
         }
         this.updateBloons();
         if(!this.poppedThisFrame)
         {
         }
         if(this.poppedThisFrame > this.poppedThisFrameMax)
         {
            this.poppedThisFrameMax = this.poppedThisFrame;
         }
         this.render();
         if(!this.ingame)
         {
            return;
         }
         if(getTimer() - this.timeLastBloon > 5000 && this.numBloons < 1 && this.gameMode != "sandboxmode")
         {
            this.noMore = true;
            this.EndLevel();
            this.endRoundCount = 0;
            return;
         }
         if(!this.noMore)
         {
            ++this.counter;
            if(this.ff)
            {
               ++this.counter;
            }
            if(this.counter > this.bloonInterval)
            {
               this.counter = 0;
               if(this.levelsArray[this.curLevel.value - 1][this.bloonIndex])
               {
                  this.NewBloon(this.levelsArray[this.curLevel.value - 1][this.bloonIndex],0,0);
                  ++this.bloonIndex;
                  this.doXPBar();
               }
               else if(!this.levelsArray[this.curLevel.value - 1][this.bloonIndex] && this.gameMode != "sandboxmode")
               {
                  this.noMore = true;
               }
            }
         }
         else if(this.gameMode == "apopalypsemode")
         {
            this.noMore = false;
            this.addMoreApopalypse();
         }
         else if(this.bloons.length < 1)
         {
            if(this.endRoundCount > 20)
            {
               this.EndLevel();
               this.endRoundCount = 0;
            }
            else
            {
               var _loc6_:* = this;
               var _loc7_:* = _loc6_.endRoundCount + 1;
               _loc6_.endRoundCount = _loc7_;
            }
         }
         this.UpdateTowers();
         this.UpdateBullets();
      }
      
      private function addMoreApopalypse() : *
      {
         var _loc1_:Tower = null;
         var _loc2_:int = 0;
         var _loc3_:int = 0;
         var _loc4_:int = 0;
         ++this.apopWave;
         if(this.apopWave < 101)
         {
            MyNK.ey.user.setAchievement(184,this.apopWave);
         }
         for each(_loc1_ in this.towerlist)
         {
            if(_loc1_.type == "money")
            {
               _loc1_.moneygain.inner.moneygain_txt.text = "+" + _loc1_.income;
               _loc1_.moneygain.gotoAndPlay(3);
               this.money.value += _loc1_.income;
            }
         }
         this.UpdateMoney();
         this.checkRank();
         this.doXPBar();
         this.output.roundnum_txt.text = this.apopWave.toString();
         _loc2_ = 0;
         while(_loc2_ < 50)
         {
            _loc3_ = Helpers.random(10) + this.apopWave;
            _loc4_ = 1;
            if(_loc3_ < 10)
            {
               _loc4_ = 1;
            }
            if(_loc3_ >= 10 && _loc3_ < 15)
            {
               _loc4_ = 2;
            }
            if(_loc3_ >= 15 && _loc3_ < 20)
            {
               _loc4_ = 3;
            }
            if(_loc3_ >= 20 && _loc3_ < 25)
            {
               _loc4_ = 4;
            }
            if(_loc3_ >= 25 && _loc3_ < 30)
            {
               _loc4_ = 5;
            }
            if(_loc3_ >= 30 && _loc3_ < 35)
            {
               _loc4_ = 6;
            }
            if(_loc3_ >= 35 && _loc3_ < 40)
            {
               _loc4_ = 7;
            }
            if(_loc3_ >= 40 && _loc3_ < 45)
            {
               _loc4_ = 8;
            }
            if(_loc3_ >= 45 && _loc3_ < 50)
            {
               _loc4_ = 9;
            }
            if(_loc3_ >= 50 && _loc3_ < 55)
            {
               _loc4_ = 10;
            }
            if(_loc3_ >= 55 && _loc3_ < 60)
            {
               _loc4_ = 11;
            }
            if(_loc3_ >= 60 && _loc3_ < 65)
            {
               _loc4_ = 12;
            }
            if(_loc3_ >= 65 && _loc3_ < 70)
            {
               _loc4_ = 13;
            }
            if(_loc3_ >= 70)
            {
               _loc4_ = 14;
            }
            this.ABTL(1,_loc4_);
            _loc2_++;
         }
      }
      
      private function updateBloons() : *
      {
         var _loc1_:Bloon = null;
         this.bloonsTemp = new Array().concat(this.bloons);
         for each(_loc1_ in this.bloonsTemp)
         {
            _loc1_.Update();
         }
      }
      
      private function render() : *
      {
         var _loc2_:Bloon = null;
         this.bloonBitmap.bitmapData.fillRect(this.viewPort,0);
         var _loc1_:uint = this.bloons.length;
         while(_loc1_ > 0)
         {
            _loc2_ = this.bloons[_loc1_ - 1];
            if(_loc2_.deleteMe)
            {
               this.bloons.splice(_loc1_ - 1,1);
            }
            else
            {
               _loc2_.render(this.bloonBitmap,this.viewPort);
            }
            _loc1_--;
         }
      }
      
      public function PoppedOne(param1:*) : *
      {
         var _loc2_:int = this.curLevel.value;
         if(this.gameMode != "sandboxmode")
         {
            ++this.userProfile.data.experience;
         }
         if(this.gameMode == "apopalypsemode")
         {
            _loc2_ = this.apopWave;
         }
         if(!param1)
         {
            --this.numBloons;
         }
         if(_loc2_ < 51)
         {
            this.money.value += this.getMoney;
         }
         else if(_loc2_ < 60)
         {
            if(Helpers.random(3) == 1)
            {
               this.money.value += this.getMoney;
            }
         }
         else if(Helpers.random(5) == 1)
         {
            this.money.value += this.getMoney;
         }
         this.UpdateMoney();
      }
      
      public function Escaped(param1:*) : *
      {
         if(!this.ingame)
         {
            return;
         }
         var _loc2_:int = this.calcRBE(param1.rank);
         this.lives.value -= _loc2_;
         this.roundinfo_mc.lives_txt.text = this.lives.value;
         if(this.lives.value < 1)
         {
            this.lives.value = 0;
            this.roundinfo_mc.lives_txt.text = this.lives.value;
            this.GameOver(false);
         }
         else
         {
            var _temp_1:* = this;
            --this.numBloons;
         }
      }
      
      public function doXPBar() : *
      {
         var _loc1_:Number = NaN;
         var _loc2_:Number = NaN;
         var _loc3_:Number = NaN;
         var _loc4_:Number = NaN;
         if(this.userProfile.data.userRank < this.XP_NEEDED.length)
         {
            _loc1_ = Number(this.userProfile.data.experience);
            _loc2_ = Number(this.userProfile.data.userRank);
            if(isNaN(_loc1_))
            {
               _loc1_ = 0;
            }
            if(isNaN(_loc2_))
            {
               _loc2_ = 1;
            }
            _loc3_ = _loc1_ / this.XP_NEEDED[_loc2_];
            this.output.xpbar.visible = true;
            this.output.xpneeded_txt.visible = true;
            _loc4_ = this.XP_NEEDED[_loc2_] - _loc1_;
            if(_loc4_ < 0)
            {
               _loc4_ = 0;
            }
            this.output.xpneeded_txt.text = "pop " + _loc4_ + " more to go up a rank";
            this.output.xpbar.scaleX = _loc3_;
         }
         else
         {
            this.output.xpneeded_txt.visible = false;
            this.output.xpbar.visible = false;
         }
      }
      
      public function EndLevel() : *
      {
         var _loc2_:int = 0;
         var _loc3_:int = 0;
         var _loc4_:Tower = null;
         if(this.userProfile.data.userRank < 16)
         {
            this.DeselectCurrent();
         }
         this.ingame = false;
         this.ClearBullets();
         this.ClearBalloons();
         this.checkRank();
         this.doXPBar();
         if(this.hasStorm && this.toweroptions.upgrade_group.monkeystormbtn.cooldown_mc.currentFrame != 1)
         {
            this.toweroptions.upgrade_group.monkeystormbtn.cooldown_mc.stop();
         }
         if(this.userProfile)
         {
            if(this.userProfile.data)
            {
               if(this.userProfile.data.userRank)
               {
                  this.output.myrank_txt.text = this.userProfile.data.userRank;
               }
            }
         }
         this.userProfile.flush();
         var _loc1_:* = new Object();
         _loc1_.rank = this.userProfile.data.userRank;
         _loc1_.xp = this.userProfile.data.experience;
         if(MyNK.ey.user.isLoggedIn())
         {
            MyNK.ey.user.data.level = this.userProfile.data.userRank;
            MyNK.ey.user.data.xp = this.userProfile.data.experience;
            MyNK.ey.user.saveData(true);
         }
         if(this.curLevel.value != this.max_level)
         {
            this.showStuff();
            _loc2_ = 99 + this.curLevel.value;
            _loc3_ = 0;
            var _loc5_:int = 0;
            var _loc6_:* = this.towerlist;
            for each(_loc5_ in _loc6_)
            {
               var _temp_2:* = _loc5_;
               _loc4_ = _loc5_;
               if(_loc4_.type == "money")
               {
                  _loc4_.moneygain.inner.moneygain_txt.text = "+" + _loc4_.income;
                  _loc4_.moneygain.gotoAndPlay(3);
                  _loc2_ += _loc4_.income;
                  if(this.premiumItems["healthybananas"] == 1)
                  {
                     _loc3_ += _loc4_.upgradeNum + 1;
                  }
               }
            }
            this.lives.value += _loc3_;
            this.money.value += _loc2_;
            this.UpdateMoney();
            this.Output("Round " + this.curLevel.value + " passed. " + _loc2_ + " money awarded. \n" + this.GetNextLevelHint());
            if(this.curLevel.value > this.max_level || Boolean(this.challenge))
            {
               this.savegame_btn.visible = false;
            }
            if(this.trackNum == 2 || this.trackNum == 15 || this.trackNum == 16 || this.trackNum == 5)
            {
               MyNK.ey.user.setAchievement(179,this.curLevel.value / this.max_level);
            }
            if(this.challenge == 3)
            {
               MyNK.ey.user.setAchievement(181,this.curLevel.value / 50);
            }
         }
         else if(this.curLevel.value == this.max_level)
         {
            this.GameOver(true);
         }
      }
      
      public function GameOver(param1:*) : *
      {
         this.ClearBullets();
         this.DeselectCurrent();
         this.ingame = false;
         if(!param1)
         {
            this.noMore = true;
            this.losepanel.gotoAndPlay("drawOn");
            this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/lostonround_" + this.curLevel.value);
         }
         else
         {
            this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/wongame");
            if(this.diff == "easy")
            {
               this.userProfile.data["bronze" + this.trackNum] = "yes";
            }
            if(this.diff == "medium")
            {
               this.userProfile.data["silver" + this.trackNum] = "yes";
            }
            if(this.diff == "hard")
            {
               this.userProfile.data["gold" + this.trackNum] = "yes";
            }
            if(this.trackNum == 2 || this.trackNum == 15 || this.trackNum == 16 || this.trackNum == 5)
            {
               MyNK.ey.user.setAchievement(179,100);
            }
            this.userProfile.data["challenge" + this.challenge] = "yes";
            this.userProfile.flush();
            this.UpdateMedals();
            if(this.challenge)
            {
               this.challengepanel.gotoAndPlay("drawOn");
               if(this.challenge == 3)
               {
                  MyNK.ey.user.setAchievement(181,100);
               }
               if(this.challenge == 4)
               {
                  MyNK.ey.user.setAchievement(182,100);
               }
            }
            else
            {
               this.winpanel.gotoAndPlay("drawOn");
            }
         }
      }
      
      public function UpdateBullets() : *
      {
         var _loc1_:int = 0;
         while(_loc1_ < this.bulletlist.length)
         {
            this.bulletlist[_loc1_].Update();
            _loc1_++;
         }
      }
      
      public function UpdateTowers() : *
      {
         var _loc2_:* = undefined;
         var _loc3_:Number = NaN;
         var _loc4_:Number = NaN;
         var _loc5_:Number = NaN;
         var _loc1_:int = 0;
         while(_loc1_ < this.towerlist.length)
         {
            _loc2_ = this.towerlist[_loc1_];
            _loc2_.Update();
            if(_loc2_.type == "dartlinggun")
            {
               _loc3_ = mouseX - _loc2_.x;
               _loc4_ = mouseY - _loc2_.y;
               _loc5_ = Math.atan(_loc4_ / _loc3_);
               _loc5_ = 180 / Math.PI * _loc5_;
               _loc2_.rotation = _loc5_ + 90;
               if(_loc2_.rotation > 90 && _loc4_ < 0)
               {
                  _loc2_.rotation -= 180;
               }
               if(_loc3_ < 0 && _loc4_ >= 0)
               {
                  _loc2_.rotation -= 180;
               }
            }
            _loc1_++;
         }
      }
      
      public function fragBurst(param1:Tower) : *
      {
         this.ShootBullet(param1,null,0,1,"frag");
         this.ShootBullet(param1,null,0.7,0.7,"frag");
         this.ShootBullet(param1,null,1,0,"frag");
         this.ShootBullet(param1,null,0.7,-0.7,"frag");
         this.ShootBullet(param1,null,0,-1,"frag");
         this.ShootBullet(param1,null,-0.7,-0.7,"frag");
         this.ShootBullet(param1,null,-1,0,"frag");
         this.ShootBullet(param1,null,-0.7,0.7,"frag");
      }
      
      public function ShootBullet(param1:Tower, param2:Bloon, param3:Number = 0, param4:Number = 0, param5:String = "none", param6:Boolean = false) : *
      {
         var _loc7_:String = null;
         var _loc13_:Bullet = null;
         var _loc14_:String = null;
         var _loc15_:Number = NaN;
         var _loc16_:Object = null;
         var _loc17_:int = 0;
         var _loc18_:Tween = null;
         var _loc19_:Tween = null;
         var _loc20_:Number = NaN;
         var _loc8_:Number = 0;
         var _loc9_:Number = 0;
         if(param1)
         {
            _loc7_ = param1.type;
            if(param5 != "none")
            {
               _loc14_ = _loc7_;
               _loc7_ = param5;
            }
            if(_loc7_ == "frag" || _loc7_ == "dartsplosion")
            {
               _loc8_ = param1.lastBul.x;
               _loc9_ = param1.lastBul.y;
            }
         }
         else
         {
            _loc7_ = this.currentTool;
         }
         if(param1)
         {
            if(param1.laser)
            {
               _loc7_ = "laser";
            }
         }
         var _loc10_:Number = 0;
         var _loc11_:Number = 0;
         var _loc12_:Number = 0;
         if(param2)
         {
            _loc11_ = param2.x - param1.x;
            _loc12_ = param2.y - param1.y;
            _loc15_ = Math.sqrt(_loc11_ * _loc11_ + _loc12_ * _loc12_);
            _loc11_ /= _loc15_;
            _loc12_ /= _loc15_;
            _loc10_ = param1.shootPower;
         }
         if(param3 != 0 || param4 != 0)
         {
            _loc11_ = param3;
            _loc12_ = param4;
            if(_loc7_ == "frag")
            {
               _loc10_ = 17;
            }
            else
            {
               _loc10_ = param1.shootPower;
            }
         }
         switch(_loc7_)
         {
            case "dart":
               if(param1.upgradeNum < 3)
               {
                  _loc13_ = new Dart();
                  break;
               }
               _loc7_ = "spikeopult";
               if(param1.upgradeNum == 3)
               {
                  _loc13_ = new SpikeyBall();
                  break;
               }
               _loc13_ = new SpikeyBalls();
               break;
            case "dartsplosion":
               _loc13_ = new DartExplode();
               break;
            case "dartlinggun":
               _loc13_ = new Dart();
               break;
            case "spikefactory":
            case "spikestorm":
               _loc13_ = new FactorySpikes();
               _loc11_ = _loc12_ = 0;
               _loc16_ = new Object();
               if(param1.targetArray.length > 0)
               {
                  _loc16_ = param1.targetArray[Helpers.randomRange(0,param1.targetArray.length - 1)];
               }
               else
               {
                  _loc16_.x = param1.x + Math.random() * 150 - 75;
                  _loc16_.y = param1.y + Math.random() * 150 - 75;
               }
               if(_loc7_ == "spikefactory")
               {
                  _loc18_ = new Tween(_loc13_,"x",Regular.easeOut,param1.x,_loc16_.x + Math.random() * 20 - 10,0.5,true);
                  _loc19_ = new Tween(_loc13_,"y",Regular.easeOut,param1.y,_loc16_.y + Math.random() * 20 - 10,0.5,true);
                  _loc18_.start();
                  _loc19_.start();
               }
               else
               {
                  _loc18_ = new Tween(_loc13_,"x",Regular.easeOut,param1.x,param3 + Math.random() * 50 - 25,0.5,true);
                  _loc19_ = new Tween(_loc13_,"y",Regular.easeOut,param1.y,param4 + Math.random() * 50 - 25,0.5,true);
                  _loc18_.start();
                  _loc19_.start();
               }
               _loc17_ = 0;
               if(param1.upgradeNum > 2)
               {
                  _loc17_ = 12;
               }
               _loc13_.pierceMax = param1.pierceMax;
               _loc13_.gotoAndStop(11 + _loc17_ - _loc13_.pierceMax);
               break;
            case "grape":
               _loc13_ = new Grape();
               break;
            case "wizard":
               _loc13_ = new MagicMissile();
               break;
            case "fireball":
               _loc13_ = new Fireball();
               break;
            case "tornado":
               _loc13_ = new Tornado();
               this.tornadoSnd.play();
               break;
            case "tempest":
               _loc13_ = new Tempest();
               this.tornadoSnd.play();
               break;
            case "monkeyace":
               _loc13_ = new Dart();
               break;
            case "ship":
               _loc13_ = new GiantDart();
               break;
            case "gluetower":
               if(param1.upgradeNum < 3)
               {
                  _loc13_ = new GlueSplat();
                  break;
               }
               _loc13_ = new GlueSplatter();
               break;
            case "boomerang":
               if(param1.upgradeNum == 3)
               {
                  _loc13_ = new Glaive();
                  break;
               }
               if(param1.upgradeNum == 4)
               {
                  _loc13_ = new LightSabre();
                  break;
               }
               if(param1.upgradeNum < 3)
               {
                  _loc13_ = new Boomerang();
               }
               break;
            case "tack":
               if(param1.upgradeNum == 3)
               {
                  _loc13_ = new Blades();
                  break;
               }
               if(param1.upgradeNum == 4)
               {
                  _loc13_ = new FireRing();
                  _loc13_.type = "firering";
                  _loc13_.icebreak = true;
                  _loc13_.leadbreak = true;
                  break;
               }
               _loc13_ = new Tack();
               break;
            case "bomb":
               if(param1.upgradeNum == 3)
               {
                  _loc13_ = new Missile();
                  break;
               }
               if(param1.upgradeNum == 4)
               {
                  _loc13_ = new MoabMissile();
                  break;
               }
               if(param1.upgradeNum < 3)
               {
                  _loc13_ = new Bomb();
               }
               break;
            case "mortar":
               _loc13_ = new MortarHit();
               break;
            case "frag":
               _loc13_ = new Frag();
               break;
            case "ice":
               _loc13_ = new IceBomb();
               break;
            case "super":
               _loc13_ = new SuperDart();
               break;
            case "laser":
               if(param1.type == "dartlinggun")
               {
                  _loc13_ = new LaserCannon();
                  break;
               }
               if(param1.upgradeNum == 4)
               {
                  _loc13_ = new SunBeam();
                  break;
               }
               if(param1.upgradeNum == 3)
               {
                  _loc13_ = new Plasma();
                  break;
               }
               if(param1.upgradeNum == 2)
               {
                  _loc13_ = new Laser();
               }
               break;
            case "spikes":
               _loc13_ = new RoadSpikes();
               _loc13_.rotation = Helpers.random(360);
               break;
            case "glue":
               _loc13_ = new Glue();
               break;
            case "pineapple":
               _loc13_ = new Pineapple();
               break;
            default:
               _loc13_ = new Dart();
         }
         if(_loc13_)
         {
            this.bulletholder.addChild(_loc13_);
            if(param1)
            {
               param1.lastBul = _loc13_;
               if(_loc7_ == "monkeyace" || _loc14_ == "monkeyace")
               {
                  _loc13_.x = param1.x + _loc11_ * 10 + param1.inner.x + param1.inner.inner.x;
                  _loc13_.y = param1.y + _loc12_ * 10 + param1.inner.y + param1.inner.inner.y;
               }
               else if(_loc7_ == "frag" || _loc7_ == "dartsplosion")
               {
                  _loc13_.x = _loc8_;
                  _loc13_.y = _loc9_;
               }
               else
               {
                  if(_loc7_ == "mortar")
                  {
                     _loc13_.x = param1.mortaraim.x + param1.x + Helpers.randomRange(-param1.scatterVal,param1.scatterVal * 2);
                     _loc13_.y = param1.mortaraim.y + param1.y + Helpers.randomRange(-param1.scatterVal,param1.scatterVal * 2);
                  }
                  else if(_loc7_ != "spikestorm")
                  {
                     _loc13_.x = param1.x + _loc11_ * 10;
                     _loc13_.y = param1.y + _loc12_ * 10;
                  }
                  _loc13_.pierceMax = param1.pierceMax;
                  if(_loc7_ == "spikestorm")
                  {
                     _loc13_.pierceMax += 8;
                  }
                  _loc13_.isspread = param1.isspread;
                  _loc13_.icebreak = param1.icebreak;
                  _loc13_.leadbreak = param1.leadbreak;
                  if(this.ff && _loc7_ == "laser" && param1.upgradeNum > 2)
                  {
                     _loc13_.pierceMax *= 1.5;
                  }
               }
               _loc13_.shooter = param1;
               _loc13_.scaleX = _loc13_.scaleY = param1.bulletScale;
            }
            else
            {
               _loc13_.x = mouseX;
               _loc13_.y = mouseY;
            }
            if(param1)
            {
               if(param1.type == "dartlinggun")
               {
                  _loc11_ += (Math.random() - 0.5) * param1.scatter;
                  _loc12_ += (Math.random() - 0.5) * param1.scatter;
                  _loc15_ = Math.sqrt(_loc11_ * _loc11_ + _loc12_ * _loc12_);
                  _loc11_ /= _loc15_;
                  _loc12_ /= _loc15_;
               }
            }
            _loc13_.vx = _loc11_ * _loc10_;
            _loc13_.vy = _loc12_ * _loc10_;
            _loc13_.game = this;
            if(!_loc13_.type)
            {
               _loc13_.type = _loc7_;
               if(_loc13_.type == "spikes" || _loc13_.type == "glue")
               {
                  _loc13_.Init();
               }
            }
            _loc13_.cacheAsBitmap = true;
            _loc20_ = Math.atan(_loc12_ / _loc11_);
            _loc20_ = 180 / Math.PI * _loc20_;
            _loc13_.rotation = _loc20_ + 90;
            if(_loc13_.rotation > 90 && _loc12_ < 0)
            {
               _loc13_.rotation -= 180;
            }
            if(_loc11_ < 0 && _loc12_ >= 0)
            {
               _loc13_.rotation -= 180;
            }
            if(param6)
            {
               _loc13_.rotation += 30;
            }
            if(_loc7_ == "spike" || _loc7_ == "spikefactory" || _loc7_ == "spikestorm")
            {
               _loc13_.rotation = Helpers.random(360);
            }
            if(param2)
            {
               if(param1.type != "dartlinggun")
               {
                  param1.rotation = _loc13_.rotation;
               }
               if(param1.rankchevron_mc)
               {
                  param1.rankchevron_mc.rotation = -param1.rotation;
               }
               if(param1.inner)
               {
                  if(_loc7_ != "laser" && Boolean(param1.inner.arm))
                  {
                     param1.inner.arm.gotoAndPlay(3);
                  }
               }
               if(_loc7_ == "tornado" || _loc7_ == "tempest")
               {
                  _loc13_.rotation = 0;
               }
            }
            this.bulletlist.push(_loc13_);
            if(param6)
            {
               this.ShootBullet(param1,param2);
            }
         }
      }
      
      public function CreateNewTower(param1:*, param2:*, param3:*, param4:Boolean = false) : *
      {
         var _loc7_:Tower = null;
         var _loc5_:int = 0;
         var _loc6_:Boolean = false;
         switch(param1)
         {
            case "dart":
               _loc5_ = this.GetPrice(this.COST_DART);
               _loc7_ = new DartMonkey();
               break;
            case "boomerang":
               _loc5_ = this.GetPrice(this.COST_BOOMERANG);
               _loc7_ = new BoomerangMonkey();
               break;
            case "wizard":
               _loc5_ = this.GetPrice(this.COST_WIZARD);
               _loc7_ = new MonkeyWizard();
               break;
            case "tack":
               _loc5_ = this.GetPrice(this.COST_TACK);
               _loc7_ = new TackTower();
               break;
            case "spikeopult":
               _loc5_ = this.GetPrice(COST_SPIKEOPULT);
               _loc7_ = new Spikeopult();
               break;
            case "bomb":
               _loc5_ = this.GetPrice(this.COST_BOMB);
               _loc7_ = new CannonTower();
               break;
            case "mortar":
               _loc5_ = this.GetPrice(this.COST_MORTAR);
               _loc7_ = new MortarTower();
               break;
            case "monkeyace":
               _loc5_ = this.GetPrice(this.COST_PLANE);
               _loc7_ = new MonkeyAce();
               break;
            case "ship":
               _loc5_ = this.GetPrice(this.COST_SHIP);
               _loc7_ = new Ship();
               break;
            case "ice":
               _loc5_ = this.GetPrice(this.COST_ICE);
               _loc7_ = new IceTower();
               break;
            case "super":
               _loc5_ = this.GetPrice(this.COST_SUPER);
               _loc7_ = new SuperMonkey();
               break;
            case "beacon":
               _loc5_ = this.GetPrice(this.COST_BEACON);
               _loc7_ = new MonkeyBeacon();
               break;
            case "gluetower":
               _loc5_ = this.GetPrice(this.COST_GLUETOWER);
               _loc7_ = new GlueMonkey();
               break;
            case "money":
               _loc5_ = this.GetPrice(this.COST_MONEYTOWER);
               _loc7_ = new BananaFarm();
               break;
            case "dartlinggun":
               _loc5_ = this.GetPrice(this.COST_DARTLINGGUN);
               _loc7_ = new DartlingGun();
               break;
            case "spikefactory":
               _loc5_ = this.GetPrice(this.COST_SPIKEFACTORY);
               _loc7_ = new SpikeFactory();
         }
         if(param4)
         {
            _loc5_ = 0;
         }
         if(_loc5_ > this.money.value)
         {
            return;
         }
         if(!param4)
         {
            this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/tower_" + param1);
            this.towerPlaceSnd.play();
         }
         this.money.value -= _loc5_;
         this.UpdateMoney();
         this.towerholder.addChild(_loc7_);
         _loc7_.x = param2;
         _loc7_.y = param3;
         _loc7_.type = param1;
         _loc7_.game = this;
         _loc7_.Init(param4);
         this.towerlist.push(_loc7_);
         if(param4)
         {
            return _loc7_;
         }
      }
      
      public function callMonkeyStorm() : *
      {
         if(this.money.value >= this.GetPrice(this.COST_MONKEYSTORM) && this.ingame)
         {
            this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/monkeystorm");
            this.money.value -= this.GetPrice(this.COST_MONKEYSTORM);
            this.stormReady = false;
            this.monkeystorm.play();
            this.toweroptions.upgrade_group.monkeystormbtn.cooldown_mc.gotoAndPlay(2);
         }
      }
      
      public function doStormHittest() : *
      {
         var _loc1_:int = 0;
         while(_loc1_ < this.bloons.length)
         {
            if(this.bloons[_loc1_].rank <= 12)
            {
               this.money.value += 2;
               this.bloons[_loc1_].deleteMe = true;
            }
            _loc1_++;
         }
         this.UpdateMoney();
      }
      
      public function SellCurrentTower() : *
      {
         if(this.haveCurTower == true)
         {
            this.money.value += Math.floor(this.SELL_RATE * this.currentTower.spentonme);
            this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/soldtower_" + this.currentTower.type);
            this.UpdateMoney();
            if(this.currentTower.type == "beacon")
            {
               if(this.currentTower.upgradeNum == 4)
               {
                  this.hasStorm = false;
               }
               this.currentTower.deleteBeacon();
            }
            if((this.currentTower.type == "monkeyace" || this.currentTower.type == "ship") && this.currentTower.upgradeNum >= 2 || this.currentTower.type == "wizard" && this.NK_Items["crystalball"])
            {
               this.currentTower.deleteCamoSee();
            }
            this.sellTowerSnd.play();
            this.RemoveTower(this.currentTower);
            this.DeselectCurrent();
         }
      }
      
      public function EnableOptions() : *
      {
         this.toweroptions.visible = true;
         this.toweroptions.sellTowerBtn.sellfor_txt.text = Math.floor(this.SELL_RATE * this.currentTower.spentonme);
      }
      
      public function DisableOptions() : *
      {
         this.toweroptions.visible = false;
      }
      
      public function RemoveTower(param1:*) : *
      {
         var _loc2_:int = 0;
         while(_loc2_ < this.towerlist.length)
         {
            if(param1 == this.towerlist[_loc2_])
            {
               this.towerlist.splice(_loc2_,1);
               this.towerholder.removeChild(param1);
               param1 = null;
               return;
            }
            _loc2_++;
         }
      }
      
      public function RemoveBullet(param1:*) : *
      {
         var _loc2_:int = 0;
         while(_loc2_ < this.bulletlist.length)
         {
            if(param1 == this.bulletlist[_loc2_])
            {
               this.bulletlist.splice(_loc2_,1);
               this.bulletholder.removeChild(param1);
               param1 = null;
               return;
            }
            _loc2_++;
         }
      }
      
      public function ClearBalloons() : *
      {
         if(!this.bloons)
         {
            return;
         }
         var _loc1_:int = 0;
         while(_loc1_ < this.bloons.length)
         {
            this.bloons[_loc1_].deleteMe = true;
            _loc1_++;
         }
      }
      
      public function ClearBullets() : *
      {
         var _loc1_:Bullet = null;
         while(this.bulletholder.numChildren)
         {
            _loc1_ = this.bulletholder.getChildAt(0);
            _loc1_.stop();
            this.bulletholder.removeChildAt(0);
            _loc1_ = null;
         }
         this.bulletlist = new Array();
      }
      
      public function ClearTowers() : *
      {
         var _loc1_:Tower = null;
         if(this.towerlist)
         {
            while(this.towerlist.length > 0)
            {
               _loc1_ = this.towerlist.shift();
               this.towerholder.removeChild(_loc1_);
               _loc1_ = null;
            }
         }
      }
      
      public function ResolveInput(param1:KeyboardEvent) : *
      {
         var _loc2_:* = param1.keyCode;
         switch(_loc2_)
         {
            case 27:
               §§push(0);
               break;
            case 68:
               §§push(1);
               break;
            case 84:
               §§push(2);
               break;
            case 82:
               §§push(3);
               break;
            case 66:
               §§push(4);
               break;
            case 73:
               §§push(5);
               break;
            case 77:
               §§push(6);
               break;
            case 71:
               §§push(7);
               break;
            case 78:
               §§push(8);
               break;
            case 65:
               §§push(9);
               break;
            case 85:
               §§push(10);
               break;
            case 87:
               §§push(11);
               break;
            case 83:
               §§push(12);
               break;
            case 70:
               §§push(13);
               break;
            case 75:
               §§push(14);
               break;
            case 69:
               §§push(15);
               break;
            case 80:
               §§push(16);
               break;
            case 8:
               §§push(17);
               break;
            default:
               if(46 === _loc2_)
               {
                  §§push(18);
                  break;
               }
               §§push(19);
         }
         switch(§§pop())
         {
            case 0:
               this.DeselectCurrent();
               break;
            case 1:
               this.SetCurrentTool("dart");
               break;
            case 2:
               if(Boolean(this.userProfile.data.towerUnlocks[1]) && Boolean(this.limitTowers[3]))
               {
                  this.SetCurrentTool("tack");
               }
               break;
            case 3:
               if(Boolean(this.userProfile.data.towerUnlocks[2]) && Boolean(this.limitTowers[4]))
               {
                  this.SetCurrentTool("boomerang");
               }
               break;
            case 4:
               if(Boolean(this.userProfile.data.towerUnlocks[3]) && Boolean(this.limitTowers[5]))
               {
                  this.SetCurrentTool("bomb");
               }
               break;
            case 5:
               if(Boolean(this.userProfile.data.towerUnlocks[5]) && Boolean(this.limitTowers[7]))
               {
                  this.SetCurrentTool("ice");
               }
               break;
            case 6:
               if(Boolean(this.userProfile.data.towerUnlocks[6]) && Boolean(this.limitTowers[8]))
               {
                  this.SetCurrentTool("mortar");
               }
               break;
            case 7:
               if(Boolean(this.userProfile.data.towerUnlocks[8]) && Boolean(this.limitTowers[10]))
               {
                  this.SetCurrentTool("gluetower");
               }
               break;
            case 8:
               if(Boolean(this.userProfile.data.towerUnlocks[9]) && Boolean(this.limitTowers[11]))
               {
                  this.SetCurrentTool("beacon");
               }
               break;
            case 9:
               if(Boolean(this.userProfile.data.towerUnlocks[11]) && Boolean(this.limitTowers[13]))
               {
                  this.SetCurrentTool("monkeyace");
               }
               break;
            case 10:
               if(Boolean(this.userProfile.data.towerUnlocks[12]) && Boolean(this.limitTowers[14]))
               {
                  this.SetCurrentTool("ship");
               }
               break;
            case 11:
               if(Boolean(this.userProfile.data.towerUnlocks[13]) && Boolean(this.limitTowers[15]))
               {
                  this.SetCurrentTool("wizard");
               }
               break;
            case 12:
               if(Boolean(this.userProfile.data.towerUnlocks[14]) && Boolean(this.limitTowers[16]))
               {
                  this.SetCurrentTool("super");
               }
               break;
            case 13:
               if(Boolean(this.userProfile.data.towerUnlocks[15]) && Boolean(this.limitTowers[17]))
               {
                  this.SetCurrentTool("money");
               }
               break;
            case 14:
               if(Boolean(this.userProfile.data.towerUnlocks[4]) && Boolean(this.limitTowers[6]))
               {
                  this.SetCurrentTool("spikes");
               }
               break;
            case 15:
               if(Boolean(this.userProfile.data.towerUnlocks[10]) && Boolean(this.limitTowers[12]))
               {
                  this.SetCurrentTool("glue");
               }
               break;
            case 16:
               if(Boolean(this.userProfile.data.towerUnlocks[7]) && Boolean(this.limitTowers[9]))
               {
                  this.SetCurrentTool("pineapple");
               }
               break;
            case 17:
               this.SellCurrentTower();
               break;
            case 18:
               this.SellCurrentTower();
         }
      }
      
      public function DeselectCurrent() : *
      {
         this.mortarAim = false;
         this.output.cancelbuybtn.visible = false;
         this.currentTool = "none";
         if(this.haveCurTower == true)
         {
            this.currentTower.hideMortarAim();
            this.currentTower.radiusmc.visible = false;
            this.haveCurTower = false;
         }
      }
      
      public function SelectTower(param1:*, param2:Boolean = false) : *
      {
         this.toweroptions.upgrade_group.x = 208;
         this.toweroptions.upgrade_group.x = 208 - param1.upgradeNum * 232;
         this.DeselectCurrent();
         this.currentTower = param1;
         this.haveCurTower = true;
         this.currentTower.radiusmc.visible = true;
         this.toweroptions.towername_txt.text = this.currentTower.towerName;
         this.toweroptions.towerlevel_txt.text = this.currentTower.upgradeNum + 1;
         this.toweroptions.Refresh();
         if(this.currentTower.type == "monkeyace")
         {
            this.towerholder.setChildIndex(this.currentTower,this.towerholder.numChildren - 1);
         }
         else
         {
            this.towerholder.setChildIndex(this.currentTower,0);
         }
         this.toweroptions.targpriority.setAIModeDo(this.currentTower.AImode);
         this.toweroptions.popcount_mc.popcount_txt.text = this.currentTower.popcount.toString();
         if(this.currentTower.type == "spikefactory" || this.currentTower.type == "beacon" || this.currentTower.type == "money" || this.currentTower.type == "ice" || this.currentTower.type == "mortar" || this.currentTower.type == "tack" || this.currentTower.type == "monkeyace")
         {
            this.toweroptions.targpriority.visible = false;
            if(this.currentTower.type == "beacon" || this.currentTower.type == "money")
            {
               this.toweroptions.popcount_mc.visible = false;
            }
            else
            {
               this.toweroptions.popcount_mc.visible = true;
            }
         }
         else
         {
            this.toweroptions.targpriority.visible = true;
            this.toweroptions.popcount_mc.visible = true;
         }
         if(this.currentTower.type == "mortar")
         {
            this.mortarAim = true;
            this.currentTower.showMortatAim();
         }
      }
      
      public function SetCurrentTool(param1:*) : *
      {
         var _loc2_:int = 0;
         switch(param1)
         {
            case "dart":
               _loc2_ = this.GetPrice(this.COST_DART);
               break;
            case "tack":
               _loc2_ = this.GetPrice(this.COST_TACK);
               break;
            case "spikes":
               _loc2_ = this.GetPrice(this.COST_SPIKES);
               break;
            case "glue":
               _loc2_ = this.GetPrice(this.COST_GLUE);
               break;
            case "gluetower":
               _loc2_ = this.GetPrice(this.COST_GLUETOWER);
               break;
            case "bomb":
               _loc2_ = this.GetPrice(this.COST_BOMB);
               break;
            case "beacon":
               _loc2_ = this.GetPrice(this.COST_BEACON);
               break;
            case "mortar":
               _loc2_ = this.GetPrice(this.COST_MORTAR);
               break;
            case "monkeyace":
               _loc2_ = this.GetPrice(this.COST_PLANE);
               break;
            case "ship":
               _loc2_ = this.GetPrice(this.COST_SHIP);
               break;
            case "ice":
               _loc2_ = this.GetPrice(this.COST_ICE);
               break;
            case "super":
               _loc2_ = this.GetPrice(this.COST_SUPER);
               break;
            case "boomerang":
               _loc2_ = this.GetPrice(this.COST_BOOMERANG);
               break;
            case "money":
               _loc2_ = this.GetPrice(this.COST_MONEYTOWER);
               break;
            case "wizard":
               _loc2_ = this.GetPrice(this.COST_WIZARD);
               break;
            case "storm":
               _loc2_ = this.GetPrice(this.COST_MONKEYSTORM);
               break;
            case "pineapple":
               _loc2_ = this.GetPrice(this.COST_PINEAPPLE);
               break;
            case "dartlinggun":
               _loc2_ = this.GetPrice(this.COST_DARTLINGGUN);
               break;
            case "spikefactory":
               _loc2_ = this.GetPrice(this.COST_SPIKEFACTORY);
         }
         if(param1 == this.currentTool)
         {
            this.DeselectCurrent();
            return;
         }
         if(_loc2_ > this.money.value)
         {
            return;
         }
         this.DeselectCurrent();
         this.towerplace.gotoAndStop("tack");
         this.towerplace.gotoAndStop(param1);
         this.currentTool = param1;
         this.output.cancelbuybtn.visible = true;
      }
      
      public function ShowTowerInfo(param1:*) : *
      {
         this.towerinfo.gotoAndStop(param1);
         this.towerinfo.visible = true;
         switch(param1)
         {
            case "dart":
               this.towerinfo.towername_txt.text = "Dart Monkey";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_DART);
               this.towerinfo.towerinfo_txt.text = "Shoots a single dart that pops a single bloon. Can convert to a spike-o-pult with level 4 upgrade. Hotkey D";
               break;
            case "tack":
               this.towerinfo.towername_txt.text = "Tack Shooter";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_TACK);
               this.towerinfo.towerinfo_txt.text = "Shoots a volley of tacks in 8 directions. Has short range, but is good for thinning out bloons at intersections and corners. Hotkey T";
               break;
            case "spikes":
               this.towerinfo.towername_txt.text = "Road Spikes";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_SPIKES);
               this.towerinfo.towerinfo_txt.text = "Place these road spikes on the track to pop bloons. Can pop 10 bloons before wearing out. Road spikes only last until the end of the round. Hotkey K";
               break;
            case "glue":
               this.towerinfo.towername_txt.text = "Monkey Glue";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_GLUE);
               this.towerinfo.towerinfo_txt.text = "Monkey glue slows down bloons. Each blob can slow down 20 bloons before wearing out. Monkey glue only lasts until the end of the round. Hotkey E";
               break;
            case "boomerang":
               this.towerinfo.towername_txt.text = "Boomerang Thrower";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_BOOMERANG);
               this.towerinfo.towerinfo_txt.text = "Throws a boomerang that follows a curved path back to the tower. Can pop multiple bloons at once. Hotkey R";
               break;
            case "bomb":
               this.towerinfo.towername_txt.text = "Bomb Tower";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_BOMB);
               this.towerinfo.towerinfo_txt.text = "Launches a bomb that explodes on impact. Can destroy many bloons at once. Hotkey B";
               break;
            case "mortar":
               this.towerinfo.towername_txt.text = "Mortar Tower";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_MORTAR);
               this.towerinfo.towerinfo_txt.text = "Targets a specific area of ground over any distance with an explosive attack. Hotkey M";
               break;
            case "ice":
               this.towerinfo.towername_txt.text = "Ice Tower";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_ICE);
               this.towerinfo.towerinfo_txt.text = "Freezes nearby bloons with every pulse. Frozen bloons are immune to anything sharp. Hotkey I";
               break;
            case "super":
               this.towerinfo.towername_txt.text = "Super Monkey";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_SUPER);
               this.towerinfo.towerinfo_txt.text = "Super monkey shoots incredibly fast. Can upgrade to Laser Vision, then Plasma Vision. Ultimate upgrade is ultimately powerful. Find out for yourself... Hotkey S";
               break;
            case "pineapple":
               this.towerinfo.towername_txt.text = "Pineapple";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_PINEAPPLE);
               this.towerinfo.towerinfo_txt.text = "Like all healthy food, pineapples explode violently shortly after being placed, so don\'t put any down until you want to blow up some bloons. Hotkey P";
               break;
            case "storm":
               this.towerinfo.towername_txt.text = "Monkey Storm";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_MONKEYSTORM);
               this.towerinfo.towerinfo_txt.text = "Call in a storm of Super Monkeys - expensive, but it will wipe the screen clean of all bloons. Has a 60 second cooldown, not counting between round time.";
               break;
            case "spikeopult":
               this.towerinfo.towername_txt.text = "Spike-o-pult";
               this.towerinfo.towercost_txt.text = this.GetPrice(COST_SPIKEOPULT);
               this.towerinfo.towerinfo_txt.text = "Hurls a huge spiked ball that can pop many bloons at once in a straight line.";
               break;
            case "beacon":
               this.towerinfo.towername_txt.text = "Monkey Beacon";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_BEACON);
               this.towerinfo.towerinfo_txt.text = "Increases the attack range of all stuff within the beacon area. Has several useful upgrades that help out nearby towers, including its ultimate ability to call in Super Monkey Storms. Hotkey N";
               break;
            case "money":
               this.towerinfo.towername_txt.text = "Banana Farm";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_MONEYTOWER);
               this.towerinfo.towerinfo_txt.text = "Generates extra money at the end of every round, but doesn\'t attack anything. Can upgrade to increase the money bonus. Hotkey F";
               break;
            case "monkeyace":
               this.towerinfo.towername_txt.text = "Monkey Ace";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_PLANE);
               this.towerinfo.towerinfo_txt.text = "The only unit that moves, the Monkey Ace patrols the skies above the action, regularly strafing the area with powerful piercing darts. Hotkey A";
               break;
            case "ship":
               this.towerinfo.towername_txt.text = "Monkey Buccaneer";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_SHIP);
               this.towerinfo.towerinfo_txt.text = "The only unit that can be placed in water - the Monkey Buccaneer has a long range and shoots a single, heavy dart. Hotkey U";
               break;
            case "wizard":
               this.towerinfo.towername_txt.text = "Monkey Apprentice";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_WIZARD);
               this.towerinfo.towerinfo_txt.text = "Trained in the ancient arts of monkey wizardry. Learns new magic spells with every upgrade. This unit is flexible and will continue randomly using his old spells with his new ones. Hotkey W";
               break;
            case "gluetower":
               this.towerinfo.towername_txt.text = "Glue Gunner";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_GLUETOWER);
               this.towerinfo.towerinfo_txt.text = "Shoots a glob of glue at at bloon, slowing it down. Ceramic bloons can be glued but will not be slowed by it. Hotkey G";
               break;
            case "dartlinggun":
               this.towerinfo.towername_txt.text = "Dartling Gun";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_DARTLINGGUN);
               this.towerinfo.towerinfo_txt.text = "Shoots darts rapidly but a little inaccurately to wherever your mouse is. You can decide exactly where this tower will shoot by moving your mouse wherever you want!";
               break;
            case "spikefactory":
               this.towerinfo.towername_txt.text = "Spike Factory";
               this.towerinfo.towercost_txt.text = this.GetPrice(this.COST_SPIKEFACTORY);
               this.towerinfo.towerinfo_txt.text = "Generates piles of roadspikes around the track automatically. Leftover spikes disappear at the end of each round.";
         }
         var _loc2_:int = int(parseInt(this.towerinfo.towercost_txt.text));
         if(_loc2_ > this.money.value)
         {
            this.towerinfo.cantafford_txt.text = "CAN\'T AFFORD";
         }
         else
         {
            this.towerinfo.cantafford_txt.text = "";
         }
      }
      
      public function HideTowerInfo() : *
      {
         this.towerinfo.visible = false;
      }
      
      public function CanAfford(param1:*) : *
      {
         switch(param1)
         {
            case "dart1":
               if(this.money.value >= this.GetPrice(this.COST_DART_PIERCE_UPGRADE))
               {
                  return true;
               }
               break;
            case "dart2":
               if(this.money.value >= this.GetPrice(this.COST_DART_RANGE_UPGRADE))
               {
                  return true;
               }
               break;
            case "dart3":
               if(this.money.value >= this.GetPrice(this.COST_DART_SPIKE_UPGRADE))
               {
                  return true;
               }
               break;
            case "dart4":
               if(this.money.value >= this.GetPrice(this.COST_DART_TRIPLE_UPGRADE))
               {
                  return true;
               }
               break;
            case "wizard1":
               if(this.money.value >= this.GetPrice(this.COST_WIZARD_INTENSESHOT_UPGRADE))
               {
                  return true;
               }
               break;
            case "wizard2":
               if(this.money.value >= this.GetPrice(this.COST_WIZARD_FIREBALL_UPGRADE))
               {
                  return true;
               }
               break;
            case "wizard3":
               if(this.money.value >= this.GetPrice(this.COST_WIZARD_TORNADO_UPGRADE))
               {
                  return true;
               }
               break;
            case "wizard4":
               if(this.money.value >= this.GetPrice(this.COST_WIZARD_TEMPEST_UPGRADE))
               {
                  return true;
               }
               break;
            case "ship1":
               if(this.money.value >= this.GetPrice(this.COST_SHIP_GRAPESHOT_UPGRADE))
               {
                  return true;
               }
               break;
            case "ship2":
               if(this.money.value >= this.GetPrice(this.COST_SHIP_CROWSNEST_UPGRADE))
               {
                  return true;
               }
               break;
            case "ship3":
               if(this.money.value >= this.GetPrice(this.COST_SHIP_RANGE_UPGRADE))
               {
                  return true;
               }
               break;
            case "ship4":
               if(this.money.value >= this.GetPrice(this.COST_SHIP_BATTLESHIP_UPGRADE))
               {
                  return true;
               }
               break;
            case "monkeyace1":
               if(this.money.value >= this.GetPrice(this.COST_PLANE_PINEAPPLE_UPGRADE))
               {
                  return true;
               }
               break;
            case "monkeyace2":
               if(this.money.value >= this.GetPrice(this.COST_PLANE_SPY_UPGRADE))
               {
                  return true;
               }
               break;
            case "monkeyace3":
               if(this.money.value >= this.GetPrice(this.COST_PLANE_RATE_UPGRADE))
               {
                  return true;
               }
               break;
            case "monkeyace4":
               if(this.money.value >= this.GetPrice(this.COST_PLANE_DARTSTORM_UPGRADE))
               {
                  return true;
               }
               break;
            case "boomerang1":
               if(this.money.value >= this.GetPrice(this.COST_BOOMERANG_PIERCE_UPGRADE))
               {
                  return true;
               }
               break;
            case "boomerang3":
               if(this.money.value >= this.GetPrice(this.COST_BOOMERANG_GLAIVE_UPGRADE))
               {
                  return true;
               }
               break;
            case "boomerang2":
               if(this.money.value >= this.GetPrice(this.COST_BOOMERANG_SONIC_UPGRADE))
               {
                  return true;
               }
               break;
            case "boomerang4":
               if(this.money.value >= this.GetPrice(this.COST_BOOMERANG_SABRE_UPGRADE))
               {
                  return true;
               }
               break;
            case "gluetower1":
               if(this.money.value >= this.GetPrice(this.COST_GLUE_STICKY_UPGRADE))
               {
                  return true;
               }
               break;
            case "gluetower2":
               if(this.money.value >= this.GetPrice(this.COST_GLUE_SOAK_UPGRADE))
               {
                  return true;
               }
               break;
            case "gluetower3":
               if(this.money.value >= this.GetPrice(this.COST_GLUE_CORROSIVE_UPGRADE))
               {
                  return true;
               }
               break;
            case "gluetower4":
               if(this.money.value >= this.GetPrice(this.COST_GLUE_SPLATTER_UPGRADE))
               {
                  return true;
               }
               break;
            case "tack1":
               if(this.money.value >= this.GetPrice(this.COST_TACK_RATE_UPGRADE))
               {
                  return true;
               }
               break;
            case "tack2":
               if(this.money.value >= this.GetPrice(this.COST_TACK_RANGE_UPGRADE))
               {
                  return true;
               }
               break;
            case "tack3":
               if(this.money.value >= this.GetPrice(this.COST_TACK_BLADE_UPGRADE))
               {
                  return true;
               }
               break;
            case "tack4":
               if(this.money.value >= this.GetPrice(this.COST_TACK_FIRE_UPGRADE))
               {
                  return true;
               }
               break;
            case "bomb1":
               if(this.money.value >= this.GetPrice(this.COST_BOMB_SIZE_UPGRADE))
               {
                  return true;
               }
               break;
            case "bomb2":
               if(this.money.value >= this.GetPrice(this.COST_BOMB_RANGE_UPGRADE))
               {
                  return true;
               }
               break;
            case "bomb3":
               if(this.money.value >= this.GetPrice(this.COST_BOMB_MISSILE_UPGRADE))
               {
                  return true;
               }
               break;
            case "bomb4":
               if(this.money.value >= this.GetPrice(this.COST_BOMB_MOABBUSTER_UPGRADE))
               {
                  return true;
               }
               break;
            case "mortar1":
               if(this.money.value >= this.GetPrice(this.COST_MORTAR_ACCURACY_UPGRADE))
               {
                  return true;
               }
               break;
            case "mortar2":
               if(this.money.value >= this.GetPrice(this.COST_MORTAR_RATE_UPGRADE))
               {
                  return true;
               }
               break;
            case "mortar3":
               if(this.money.value >= this.GetPrice(this.COST_MORTAR_BLOONBUSTER_UPGRADE))
               {
                  return true;
               }
               break;
            case "mortar4":
               if(this.money.value >= this.GetPrice(this.COST_MORTAR_BATTERY_UPGRADE))
               {
                  return true;
               }
               break;
            case "ice1":
               if(this.money.value >= this.GetPrice(this.COST_ICE_ENHANCE_UPGRADE))
               {
                  return true;
               }
               break;
            case "ice2":
               if(this.money.value >= this.GetPrice(this.COST_ICE_PERMAFROST_UPGRADE))
               {
                  return true;
               }
               break;
            case "ice3":
               if(this.money.value >= this.GetPrice(this.COST_ICE_SNAP_UPGRADE))
               {
                  return true;
               }
               break;
            case "ice4":
               if(this.money.value >= this.GetPrice(this.COST_ICE_AURA_UPGRADE))
               {
                  return true;
               }
               break;
            case "super1":
               if(this.money.value >= this.GetPrice(this.COST_SUPER_RANGE_UPGRADE))
               {
                  return true;
               }
               break;
            case "super2":
               if(this.money.value >= this.GetPrice(this.COST_SUPER_LASER_UPGRADE))
               {
                  return true;
               }
               break;
            case "super3":
               if(this.money.value >= this.GetPrice(this.COST_SUPER_PLASMA_UPGRADE))
               {
                  return true;
               }
               break;
            case "super4":
               if(this.money.value >= this.GetPrice(this.COST_SUPER_SUNGOD_UPGRADE))
               {
                  return true;
               }
               break;
            case "beacon1":
               if(this.money.value >= this.GetPrice(this.COST_BEACON_RANGE_UPGRADE))
               {
                  return true;
               }
               break;
            case "beacon2":
               if(this.money.value >= this.GetPrice(this.COST_BEACON_DRUMS_UPGRADE))
               {
                  return true;
               }
               break;
            case "beacon3":
               if(this.money.value >= this.GetPrice(this.COST_BEACON_SEEINVIS_UPGRADE))
               {
                  return true;
               }
               break;
            case "beacon4":
               if(this.money.value >= this.GetPrice(this.COST_BEACON_STORM_UPGRADE))
               {
                  return true;
               }
               break;
            case "money1":
               if(this.money.value >= this.GetPrice(this.COST_MONEY_MORENANAS_UPGRADE))
               {
                  return true;
               }
               break;
            case "money2":
               if(this.money.value >= this.GetPrice(this.COST_MONEY_PLANTATION_UPGRADE))
               {
                  return true;
               }
               break;
            case "money3":
               if(this.money.value >= this.GetPrice(this.COST_MONEY_REPUBLIC_UPGRADE))
               {
                  return true;
               }
               break;
            case "money4":
               if(this.money.value >= this.GetPrice(this.COST_MONEY_BRF_UPGRADE))
               {
                  return true;
               }
               break;
            case "dartlinggun1":
               if(this.money.value >= this.GetPrice(this.COST_DARTLING_ACCURACY_UPGRADE))
               {
                  return true;
               }
               break;
            case "dartlinggun2":
               if(this.money.value >= this.GetPrice(this.COST_DARTLING_PIERCE_UPGRADE))
               {
                  return true;
               }
               break;
            case "dartlinggun3":
               if(this.money.value >= this.GetPrice(this.COST_DARTLING_SPEED_UPGRADE))
               {
                  return true;
               }
               break;
            case "dartlinggun4":
               if(this.money.value >= this.GetPrice(this.COST_DARTLING_LASER_UPGRADE))
               {
                  return true;
               }
               break;
            case "spikefactory1":
               if(this.money.value >= this.GetPrice(this.COST_SPIKEFACTORY_SPEED_UPGRADE))
               {
                  return true;
               }
               break;
            case "spikefactory2":
               if(this.money.value >= this.GetPrice(this.COST_SPIKEFACTORY_CAPACITY_UPGRADE))
               {
                  return true;
               }
               break;
            case "spikefactory3":
               if(this.money.value >= this.GetPrice(this.COST_SPIKEFACTORY_HOT_UPGRADE))
               {
                  return true;
               }
               break;
            case "spikefactory4":
               if(this.money.value >= this.GetPrice(this.COST_SPIKEFACTORY_STORM_UPGRADE))
               {
                  return true;
               }
         }
         return false;
      }
      
      public function GetUpgradeCost(param1:*) : *
      {
         var _loc2_:String = this.currentTower.type + param1;
         var _loc3_:String = _loc2_;
         switch(_loc3_)
         {
            case "dart1":
               §§push(0);
               break;
            case "dart2":
               §§push(1);
               break;
            case "dart3":
               §§push(2);
               break;
            case "dart4":
               §§push(3);
               break;
            case "dartlinggun1":
               §§push(4);
               break;
            case "dartlinggun2":
               §§push(5);
               break;
            case "dartlinggun3":
               §§push(6);
               break;
            case "dartlinggun4":
               §§push(7);
               break;
            case "spikefactory1":
               §§push(8);
               break;
            case "spikefactory2":
               §§push(9);
               break;
            case "spikefactory3":
               §§push(10);
               break;
            case "spikefactory4":
               §§push(11);
               break;
            case "wizard1":
               §§push(12);
               break;
            case "wizard2":
               §§push(13);
               break;
            case "wizard3":
               §§push(14);
               break;
            case "wizard4":
               §§push(15);
               break;
            case "ship1":
               §§push(16);
               break;
            case "ship2":
               §§push(17);
               break;
            case "ship3":
               §§push(18);
               break;
            case "ship4":
               §§push(19);
               break;
            case "monkeyace1":
               §§push(20);
               break;
            case "monkeyace2":
               §§push(21);
               break;
            case "monkeyace3":
               §§push(22);
               break;
            case "monkeyace4":
               §§push(23);
               break;
            case "boomerang1":
               §§push(24);
               break;
            case "boomerang3":
               §§push(25);
               break;
            case "boomerang2":
               §§push(26);
               break;
            case "boomerang4":
               §§push(27);
               break;
            case "tack1":
               §§push(28);
               break;
            case "tack3":
               §§push(29);
               break;
            case "tack2":
               §§push(30);
               break;
            case "tack4":
               §§push(31);
               break;
            case "gluetower1":
               §§push(32);
               break;
            case "gluetower2":
               §§push(33);
               break;
            case "gluetower3":
               §§push(34);
               break;
            case "gluetower4":
               §§push(35);
               break;
            case "bomb1":
               §§push(36);
               break;
            case "bomb2":
               §§push(37);
               break;
            case "bomb3":
               §§push(38);
               break;
            case "bomb4":
               §§push(39);
               break;
            case "mortar1":
               §§push(40);
               break;
            case "mortar2":
               §§push(41);
               break;
            case "mortar3":
               §§push(42);
               break;
            case "mortar4":
               §§push(43);
               break;
            case "ice1":
               §§push(44);
               break;
            case "ice2":
               §§push(45);
               break;
            case "ice3":
               §§push(46);
               break;
            case "ice4":
               §§push(47);
               break;
            case "super1":
               §§push(48);
               break;
            case "super2":
               §§push(49);
               break;
            case "super3":
               §§push(50);
               break;
            case "super4":
               §§push(51);
               break;
            case "beacon1":
               §§push(52);
               break;
            case "beacon2":
               §§push(53);
               break;
            case "beacon3":
               §§push(54);
               break;
            case "beacon4":
               §§push(55);
               break;
            case "money1":
               §§push(56);
               break;
            case "money2":
               §§push(57);
               break;
            case "money3":
               §§push(58);
               break;
            case "money4":
               §§push(59);
               break;
            case "spikeopult1":
               §§push(60);
               break;
            case "spikeopult2":
               §§push(61);
               break;
            case "spikeopult3":
               §§push(62);
               break;
            default:
               if("spikeopult4" === _loc3_)
               {
                  §§push(63);
                  break;
               }
               §§push(64);
         }
         switch(§§pop())
         {
            case 0:
               return this.GetPrice(this.COST_DART_PIERCE_UPGRADE);
            case 1:
               return this.GetPrice(this.COST_DART_RANGE_UPGRADE);
            case 2:
               return this.GetPrice(this.COST_DART_SPIKE_UPGRADE);
            case 3:
               return this.GetPrice(this.COST_DART_TRIPLE_UPGRADE);
            case 4:
               return this.GetPrice(this.COST_DARTLING_ACCURACY_UPGRADE);
            case 5:
               return this.GetPrice(this.COST_DARTLING_PIERCE_UPGRADE);
            case 6:
               return this.GetPrice(this.COST_DARTLING_SPEED_UPGRADE);
            case 7:
               return this.GetPrice(this.COST_DARTLING_LASER_UPGRADE);
            case 8:
               return this.GetPrice(this.COST_SPIKEFACTORY_SPEED_UPGRADE);
            case 9:
               return this.GetPrice(this.COST_SPIKEFACTORY_CAPACITY_UPGRADE);
            case 10:
               return this.GetPrice(this.COST_SPIKEFACTORY_HOT_UPGRADE);
            case 11:
               return this.GetPrice(this.COST_SPIKEFACTORY_STORM_UPGRADE);
            case 12:
               return this.GetPrice(this.COST_WIZARD_INTENSESHOT_UPGRADE);
            case 13:
               return this.GetPrice(this.COST_WIZARD_FIREBALL_UPGRADE);
            case 14:
               return this.GetPrice(this.COST_WIZARD_TORNADO_UPGRADE);
            case 15:
               return this.GetPrice(this.COST_WIZARD_TEMPEST_UPGRADE);
            case 16:
               return this.GetPrice(this.COST_SHIP_GRAPESHOT_UPGRADE);
            case 17:
               return this.GetPrice(this.COST_SHIP_CROWSNEST_UPGRADE);
            case 18:
               return this.GetPrice(this.COST_SHIP_RANGE_UPGRADE);
            case 19:
               return this.GetPrice(this.COST_SHIP_BATTLESHIP_UPGRADE);
            case 20:
               return this.GetPrice(this.COST_PLANE_PINEAPPLE_UPGRADE);
            case 21:
               return this.GetPrice(this.COST_PLANE_SPY_UPGRADE);
            case 22:
               return this.GetPrice(this.COST_PLANE_RATE_UPGRADE);
            case 23:
               return this.GetPrice(this.COST_PLANE_DARTSTORM_UPGRADE);
            case 24:
               return this.GetPrice(this.COST_BOOMERANG_PIERCE_UPGRADE);
            case 25:
               return this.GetPrice(this.COST_BOOMERANG_GLAIVE_UPGRADE);
            case 26:
               return this.GetPrice(this.COST_BOOMERANG_SONIC_UPGRADE);
            case 27:
               return this.GetPrice(this.COST_BOOMERANG_SABRE_UPGRADE);
            case 28:
               return this.GetPrice(this.COST_TACK_RATE_UPGRADE);
            case 29:
               return this.GetPrice(this.COST_TACK_BLADE_UPGRADE);
            case 30:
               return this.GetPrice(this.COST_TACK_RANGE_UPGRADE);
            case 31:
               return this.GetPrice(this.COST_TACK_FIRE_UPGRADE);
            case 32:
               return this.GetPrice(this.COST_GLUE_STICKY_UPGRADE);
            case 33:
               return this.GetPrice(this.COST_GLUE_SOAK_UPGRADE);
            case 34:
               return this.GetPrice(this.COST_GLUE_CORROSIVE_UPGRADE);
            case 35:
               return this.GetPrice(this.COST_GLUE_SPLATTER_UPGRADE);
            case 36:
               return this.GetPrice(this.COST_BOMB_SIZE_UPGRADE);
            case 37:
               return this.GetPrice(this.COST_BOMB_RANGE_UPGRADE);
            case 38:
               return this.GetPrice(this.COST_BOMB_MISSILE_UPGRADE);
            case 39:
               return this.GetPrice(this.COST_BOMB_MOABBUSTER_UPGRADE);
            case 40:
               return this.GetPrice(this.COST_MORTAR_ACCURACY_UPGRADE);
            case 41:
               return this.GetPrice(this.COST_MORTAR_RATE_UPGRADE);
            case 42:
               return this.GetPrice(this.COST_MORTAR_BLOONBUSTER_UPGRADE);
            case 43:
               return this.GetPrice(this.COST_MORTAR_BATTERY_UPGRADE);
            case 44:
               return this.GetPrice(this.COST_ICE_ENHANCE_UPGRADE);
            case 45:
               return this.GetPrice(this.COST_ICE_PERMAFROST_UPGRADE);
            case 46:
               return this.GetPrice(this.COST_ICE_SNAP_UPGRADE);
            case 47:
               return this.GetPrice(this.COST_ICE_AURA_UPGRADE);
            case 48:
               return this.GetPrice(this.COST_SUPER_RANGE_UPGRADE);
            case 49:
               return this.GetPrice(this.COST_SUPER_LASER_UPGRADE);
            case 50:
               return this.GetPrice(this.COST_SUPER_PLASMA_UPGRADE);
            case 51:
               return this.GetPrice(this.COST_SUPER_SUNGOD_UPGRADE);
            case 52:
               return this.GetPrice(this.COST_BEACON_RANGE_UPGRADE);
            case 53:
               return this.GetPrice(this.COST_BEACON_DRUMS_UPGRADE);
            case 54:
               return this.GetPrice(this.COST_BEACON_SEEINVIS_UPGRADE);
            case 55:
               return this.GetPrice(this.COST_BEACON_STORM_UPGRADE);
            case 56:
               return this.GetPrice(this.COST_MONEY_MORENANAS_UPGRADE);
            case 57:
               return this.GetPrice(this.COST_MONEY_PLANTATION_UPGRADE);
            case 58:
               return this.GetPrice(this.COST_MONEY_REPUBLIC_UPGRADE);
            case 59:
               return this.GetPrice(this.COST_MONEY_BRF_UPGRADE);
            case 60:
               return this.GetPrice(COST_SPIKEOPULT_RANGE_UPGRADE);
            case 61:
               return this.GetPrice(COST_SPIKEOPULT_JUGGERNAUT_UPGRADE);
            case 62:
               return this.GetPrice(COST_SPIKEOPULT_RATE_UPGRADE);
            case 63:
               return this.GetPrice(COST_SPIKEOPULT_MULTISHOT_UPGRADE);
            default:
               return;
         }
      }
      
      public function GetUpgrade(param1:*, param2:Boolean = false) : *
      {
         var _loc3_:GTween = null;
         if(!param2)
         {
            this.tracker.trackPageview("/BTD4/trackNum" + this.trackNum + "/" + this.diff + "/towerupgrade_" + this.currentTower.type + "_" + param1);
         }
         switch(param1)
         {
            case "dart1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DART_PIERCE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DART_PIERCE_UPGRADE);
               this.currentTower.upgrade1 = true;
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "dart")
               {
                  this.currentTower.pierceMax += 1;
               }
               break;
            case "dart2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DART_RANGE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DART_RANGE_UPGRADE);
               this.currentTower.upgrade2 = true;
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "dart")
               {
                  this.currentTower.attackRadius += 25;
               }
               break;
            case "dart3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DART_SPIKE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DART_SPIKE_UPGRADE);
               this.currentTower.upgrade3 = true;
               this.currentTower.convertTo("spikeopult");
               this.currentTower.upgradeNum = 3;
               break;
            case "dart4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DART_TRIPLE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DART_TRIPLE_UPGRADE);
               this.currentTower.upgrade4 = true;
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "dart")
               {
                  this.currentTower.pierceMax += 30;
                  this.currentTower.attackRate -= 5;
                  this.currentTower.bulHitRadius += 8;
                  this.currentTower.attackRadius += 25;
                  this.currentTower.shootPower += 5;
               }
               break;
            case "spikefactory1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SPIKEFACTORY_SPEED_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SPIKEFACTORY_SPEED_UPGRADE);
               this.currentTower.upgrade1 = true;
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "spikefactory")
               {
                  this.currentTower.attackRate = 50;
               }
               break;
            case "spikefactory2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SPIKEFACTORY_CAPACITY_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SPIKEFACTORY_CAPACITY_UPGRADE);
               this.currentTower.upgrade2 = true;
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "spikefactory")
               {
                  this.currentTower.pierceMax = 10;
               }
               break;
            case "spikefactory3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SPIKEFACTORY_HOT_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SPIKEFACTORY_HOT_UPGRADE);
               this.currentTower.upgrade3 = true;
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "spikefactory")
               {
                  this.currentTower.icebreak = true;
                  this.currentTower.leadbreak = true;
               }
               break;
            case "spikefactory4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SPIKEFACTORY_STORM_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SPIKEFACTORY_STORM_UPGRADE);
               this.currentTower.upgrade4 = true;
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "spikefactory")
               {
                  this.currentTower.timeSinceSpecial = 0;
                  this.currentTower.specialCooldown = 500;
               }
               break;
            case "dartlinggun1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DARTLING_ACCURACY_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DARTLING_ACCURACY_UPGRADE);
               this.currentTower.upgrade1 = true;
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "dartlinggun")
               {
                  this.currentTower.scatter = 0.2;
               }
               break;
            case "dartlinggun2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DARTLING_PIERCE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DARTLING_PIERCE_UPGRADE);
               this.currentTower.upgrade2 = true;
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "dartlinggun")
               {
                  this.currentTower.shootPower = 35;
                  this.currentTower.pierceMax = 3;
               }
               break;
            case "dartlinggun3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DARTLING_SPEED_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DARTLING_SPEED_UPGRADE);
               this.currentTower.upgrade3 = true;
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "dartlinggun")
               {
                  this.currentTower.attackRate = 2;
               }
               break;
            case "dartlinggun4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_DARTLING_LASER_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_DARTLING_LASER_UPGRADE);
               this.currentTower.upgrade4 = true;
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "dartlinggun")
               {
                  this.currentTower.attackRate = 2;
                  this.currentTower.laser = true;
                  this.currentTower.pierceMax += 13;
                  this.currentTower.icebreak = true;
                  this.currentTower.leadbreak = true;
                  this.currentTower.laser = true;
               }
               break;
            case "wizard1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_WIZARD_INTENSESHOT_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_WIZARD_INTENSESHOT_UPGRADE);
               this.currentTower.upgradeNum = 1;
               this.currentTower.pierceMax += 5;
               this.currentTower.bulletScale = 1.5;
               this.currentTower.towerName = "Monkey Sorceror";
               break;
            case "wizard2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_WIZARD_FIREBALL_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_WIZARD_FIREBALL_UPGRADE);
               this.currentTower.upgradeNum = 2;
               this.currentTower.pierceMax += 5;
               this.currentTower.towerName = "Monkey Mage";
               break;
            case "wizard3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_WIZARD_TORNADO_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_WIZARD_TORNADO_UPGRADE);
               this.currentTower.upgradeNum = 3;
               this.currentTower.pierceMax += 30;
               this.currentTower.towerName = "Monkey Archmage";
               break;
            case "wizard4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_WIZARD_TEMPEST_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_WIZARD_TEMPEST_UPGRADE);
               this.currentTower.upgradeNum = 4;
               this.currentTower.attackRate -= 5;
               this.currentTower.bulletScale = 1.4;
               this.currentTower.pierceMax += 125;
               this.currentTower.towerName = "Monkey Wizard";
               break;
            case "tack1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_TACK_RATE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_TACK_RATE_UPGRADE);
               this.currentTower.upgrade1 = true;
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "tack")
               {
                  this.currentTower.attackRate -= 15;
               }
               break;
            case "tack2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_TACK_RANGE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_TACK_RANGE_UPGRADE);
               this.currentTower.upgrade3 = true;
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "tack")
               {
                  this.currentTower.bulletScale = 1.3;
                  this.currentTower.shootPower += 2;
                  this.currentTower.attackRadius += 10;
               }
               break;
            case "tack3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_TACK_BLADE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_TACK_BLADE_UPGRADE);
               this.currentTower.upgrade2 = true;
               this.currentTower.upgradeNum = 3;
               this.currentTower.towerName = "Blade Shooter";
               if(this.currentTower.type == "tack")
               {
                  this.currentTower.attackRate -= 5;
                  this.currentTower.bulHitRadius = 10;
                  this.currentTower.transformed = true;
                  this.currentTower.timeSinceLastShot = 0;
               }
               break;
            case "tack4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_TACK_FIRE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_TACK_FIRE_UPGRADE);
               this.currentTower.upgrade4 = true;
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "tack")
               {
                  this.currentTower.towerName = "Fire Ring";
                  this.currentTower.attackRate -= 12;
                  this.currentTower.attackRadius += 10;
                  this.currentTower.bulHitRadius = this.currentTower.attackRadius;
               }
               break;
            case "boomerang1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOOMERANG_PIERCE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOOMERANG_PIERCE_UPGRADE);
               this.currentTower.upgrade1 = true;
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "boomerang")
               {
                  this.currentTower.pierceMax += 4;
               }
               break;
            case "boomerang2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOOMERANG_SONIC_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOOMERANG_SONIC_UPGRADE);
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "boomerang")
               {
                  this.currentTower.icebreak = true;
               }
               break;
            case "boomerang3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOOMERANG_GLAIVE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOOMERANG_GLAIVE_UPGRADE);
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "boomerang")
               {
                  this.currentTower.towerName = "Glaive Thrower";
                  this.currentTower.pierceMax += 5;
                  this.currentTower.bulHitRadius += 3;
                  this.currentTower.attackRate -= 3;
                  this.currentTower.timeSinceLastShot = 0;
               }
               break;
            case "boomerang4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOOMERANG_SABRE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOOMERANG_SABRE_UPGRADE);
               this.currentTower.towerName = "Lightsabre Thrower";
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "boomerang")
               {
                  this.currentTower.pierceMax += 58;
                  this.currentTower.leadbreak = true;
                  this.currentTower.bulHitRadius += 10;
               }
               break;
            case "ship1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SHIP_GRAPESHOT_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SHIP_GRAPESHOT_UPGRADE);
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "ship")
               {
               }
               break;
            case "ship2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SHIP_CROWSNEST_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SHIP_CROWSNEST_UPGRADE);
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "ship")
               {
               }
               break;
            case "ship3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SHIP_RANGE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SHIP_RANGE_UPGRADE);
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "ship")
               {
                  this.currentTower.attackRadius += 30;
               }
               break;
            case "ship4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SHIP_BATTLESHIP_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SHIP_BATTLESHIP_UPGRADE);
               this.currentTower.upgradeNum = 4;
               this.currentTower.towerName = "Battleship";
               if(this.currentTower.type == "ship")
               {
                  this.currentTower.attackRate = 10;
                  this.currentTower.pierceMax *= 2;
               }
               break;
            case "monkeyace1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_PLANE_PINEAPPLE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_PLANE_PINEAPPLE_UPGRADE);
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "monkeyace")
               {
               }
               break;
            case "monkeyace2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_PLANE_SPY_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_PLANE_SPY_UPGRADE);
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "monkeyace")
               {
               }
               break;
            case "monkeyace3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_PLANE_RATE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_PLANE_RATE_UPGRADE);
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "monkeyace")
               {
                  this.currentTower.attackRate = 50;
               }
               break;
            case "monkeyace4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_PLANE_DARTSTORM_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_PLANE_DARTSTORM_UPGRADE);
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "monkeyace")
               {
                  this.currentTower.attackRate = 35;
                  this.currentTower.towerName = "Dart Storm";
               }
               break;
            case "bomb1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOMB_SIZE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOMB_SIZE_UPGRADE);
               this.currentTower.upgrade1 = true;
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "bomb")
               {
                  this.currentTower.bulletScale = 1.5;
                  this.currentTower.bulHitRadius += 5;
                  this.currentTower.pierceMax += 10;
               }
               break;
            case "bomb2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOMB_RANGE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOMB_RANGE_UPGRADE);
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "bomb")
               {
                  this.currentTower.attackRadius += 20;
               }
               break;
            case "bomb3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOMB_MISSILE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOMB_MISSILE_UPGRADE);
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "bomb")
               {
                  this.currentTower.transformed = true;
                  this.currentTower.shootPower = 25;
                  this.currentTower.attackRate -= 8;
                  this.currentTower.attackRadius += 5;
                  this.currentTower.towerName = "Missile Launcher";
                  this.currentTower.timeSinceLastShot = 0;
                  this.currentTower.pierceMax += 5;
               }
               break;
            case "bomb4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BOMB_MOABBUSTER_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BOMB_MOABBUSTER_UPGRADE);
               this.currentTower.upgradeNum = 4;
               this.currentTower.towerName = "MOAB Mauler";
               this.currentTower.attackRate -= 5;
               this.currentTower.moabkill = true;
               this.currentTower.bulHitRadius += 5;
               this.currentTower.pierceMax += 5;
               break;
            case "mortar1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MORTAR_ACCURACY_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MORTAR_ACCURACY_UPGRADE);
               this.currentTower.upgradeNum = 1;
               this.currentTower.scatterVal = 30;
               this.currentTower.mortaraim.width = this.currentTower.mortaraim.height = this.currentTower.scatterVal * 2;
               break;
            case "mortar2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MORTAR_RATE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MORTAR_RATE_UPGRADE);
               this.currentTower.upgradeNum = 2;
               this.currentTower.attackRate -= 20;
               break;
            case "mortar3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MORTAR_BLOONBUSTER_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MORTAR_BLOONBUSTER_UPGRADE);
               this.currentTower.upgradeNum = 3;
               break;
            case "mortar4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MORTAR_BATTERY_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MORTAR_BATTERY_UPGRADE);
               this.currentTower.towerName = "Mortar Battery";
               this.currentTower.upgradeNum = 4;
               this.currentTower.attackRate /= 3;
               break;
            case "gluetower1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_GLUE_STICKY_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_GLUE_STICKY_UPGRADE);
               this.currentTower.upgradeNum = 1;
               this.currentTower.glueLen += 400;
               break;
            case "gluetower2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_GLUE_SOAK_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_GLUE_SOAK_UPGRADE);
               this.currentTower.upgradeNum = 2;
               break;
            case "gluetower3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_GLUE_CORROSIVE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_GLUE_CORROSIVE_UPGRADE);
               this.currentTower.upgradeNum = 3;
               break;
            case "gluetower4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_GLUE_SPLATTER_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_GLUE_SPLATTER_UPGRADE);
               this.currentTower.upgradeNum = 4;
               this.currentTower.pierceMax = 25;
               break;
            case "ice1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_ICE_ENHANCE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_ICE_ENHANCE_UPGRADE);
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "ice")
               {
                  this.currentTower.freezeLen += 20;
                  this.currentTower.bulletScale = 1;
                  this.currentTower.attackRadius += 15;
               }
               break;
            case "ice2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_ICE_PERMAFROST_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_ICE_PERMAFROST_UPGRADE);
               this.currentTower.upgradeNum = 2;
               break;
            case "ice3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_ICE_SNAP_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_ICE_SNAP_UPGRADE);
               this.currentTower.upgradeNum = 3;
               break;
            case "ice4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_ICE_AURA_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_ICE_AURA_UPGRADE);
               this.currentTower.attackRadius += 30;
               this.currentTower.upgradeNum = 4;
               this.currentTower.bulletScale = 1.2;
               break;
            case "super1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SUPER_RANGE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SUPER_RANGE_UPGRADE);
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "super")
               {
                  this.currentTower.attackRadius += 60;
               }
               break;
            case "super2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SUPER_LASER_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SUPER_LASER_UPGRADE);
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "super")
               {
                  this.currentTower.pierceMax += 1;
                  this.currentTower.icebreak = true;
                  this.currentTower.laser = true;
                  this.currentTower.bulHitRadius += 5;
               }
               break;
            case "super3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SUPER_PLASMA_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SUPER_PLASMA_UPGRADE);
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "super")
               {
                  this.currentTower.pierceMax += 1;
                  this.currentTower.icebreak = true;
                  this.currentTower.leadbreak = true;
                  this.currentTower.laser = true;
                  this.currentTower.attackRate = 1;
               }
               break;
            case "super4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_SUPER_SUNGOD_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_SUPER_SUNGOD_UPGRADE);
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "super")
               {
                  this.currentTower.pierceMax += 10;
                  this.currentTower.shootPower = 25;
                  this.currentTower.bulHitRadius += 10;
                  this.currentTower.towerName = "Sun God";
               }
               break;
            case "beacon1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BEACON_RANGE_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BEACON_RANGE_UPGRADE);
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "beacon")
               {
                  this.currentTower.attackRadius += 30;
               }
               break;
            case "beacon2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BEACON_DRUMS_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BEACON_DRUMS_UPGRADE);
               this.currentTower.upgradeNum = 2;
               break;
            case "beacon3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BEACON_SEEINVIS_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BEACON_SEEINVIS_UPGRADE);
               this.currentTower.upgradeNum = 3;
               break;
            case "beacon4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_BEACON_STORM_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_BEACON_STORM_UPGRADE);
               this.currentTower.upgradeNum = 4;
               this.stormReady = true;
               this.hasStorm = true;
               this.currentTower.towerName = "Monkey Storm Beacon";
               break;
            case "money1":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MONEY_MORENANAS_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MONEY_MORENANAS_UPGRADE);
               this.currentTower.upgradeNum = 1;
               if(this.currentTower.type == "money")
               {
                  this.currentTower.income += 40;
               }
               break;
            case "money2":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MONEY_PLANTATION_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MONEY_PLANTATION_UPGRADE);
               this.currentTower.upgradeNum = 2;
               if(this.currentTower.type == "money")
               {
                  this.currentTower.towerName = "Banana Plantation";
                  this.currentTower.income = 250;
               }
               break;
            case "money3":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MONEY_REPUBLIC_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MONEY_REPUBLIC_UPGRADE);
               this.currentTower.upgradeNum = 3;
               if(this.currentTower.type == "money")
               {
                  this.currentTower.towerName = "Banana Republic";
                  this.currentTower.income = 500;
               }
               break;
            case "money4":
               if(!param2)
               {
                  this.money.value -= this.GetPrice(this.COST_MONEY_BRF_UPGRADE);
               }
               this.currentTower.spentonme += this.GetPrice(this.COST_MONEY_BRF_UPGRADE);
               this.currentTower.upgradeNum = 4;
               if(this.currentTower.type == "money")
               {
                  this.currentTower.towerName = "B.R.F";
                  this.currentTower.income = 2000;
               }
         }
         this.currentTower.gotoAndStop(this.currentTower.upgradeNum + 1);
         this.currentTower.CalcRadius();
         if(!param2)
         {
            _loc3_ = new GTween(this.toweroptions.upgrade_group,0.5,{"x":208 - 232 * this.currentTower.upgradeNum});
            _loc3_.play();
            this.UpdateMoney();
         }
      }
      
      public function UpdateMoney() : *
      {
         this.roundinfo_mc.money_txt.text = this.money.value;
         this.roundinfo_mc.lives_txt.text = this.lives.value;
         if(this.currentTower != null)
         {
            this.toweroptions.popcount_mc.popcount_txt.text = this.currentTower.popcount.toString();
            if(this.currentTower.upgradeNum < 4)
            {
               this.toweroptions.upgrade_group["upgrade" + (this.currentTower.upgradeNum + 1)].CheckAfford();
            }
         }
      }
      
      public function Output(param1:*) : *
      {
         this.output.output_txt.text = param1;
      }
      
      public function SetUpSound() : *
      {
      }
      
      public function GetPrice(param1:*) : *
      {
         var _loc2_:Number = NaN;
         _loc2_ = param1 * this.costmult;
         _loc2_ /= 5;
         _loc2_ = Math.round(_loc2_);
         return _loc2_ * 5;
      }
      
      public function NewBloon(param1:int, param2:Number, param3:Number, param4:Bloon = null) : *
      {
         var _loc5_:int = 0;
         var _loc6_:Bloon = null;
         this.timeLastBloon = getTimer();
         ++this.numBloons;
         _loc5_ = param1;
         if(_loc5_ > 14)
         {
            return;
         }
         _loc6_ = new Bloon(_loc5_);
         if(!param4)
         {
            _loc6_.track = this.tracks[Helpers.random(this.tracks.length) - 1];
         }
         else
         {
            _loc6_.track = param4.track;
            _loc6_.destIndex = param4.destIndex;
            _loc6_.prog = param4.prog;
         }
         this.bloons.push(_loc6_);
         _loc6_.x = param2;
         _loc6_.y = param3;
         _loc6_.game = this;
         _loc6_.parentBloon = param4;
         _loc6_.Init();
         if(param4 != null)
         {
            if(Boolean(param4.freezer) && param4.snapfrozen)
            {
               _loc6_.freezeMe(false,null,param4);
            }
            if(param4.gluer)
            {
               if(param4.gluer.upgradeNum > 1)
               {
                  _loc6_.glueMe(null,param4);
               }
            }
         }
      }
      
      public function freePlayMode() : *
      {
         this.startrnd_btn.visible = true;
         this.Output("Free play mode! See how far you can get - you cannot save your game in free play mode. Good luck.");
         this.doAlert("While freeplay mode is awesome and fun, the monkeys can only take so much before you see lots of lag and maybe even game instability. Have fun anyway!");
      }
      
      public function doAlert(param1:String) : *
      {
         this.alertbox.msg_txt.text = param1;
         this.alertbox.visible = true;
      }
      
      public function endOutput(param1:MouseEvent) : *
      {
      }
      
      public function checkRank() : *
      {
         var _loc1_:int = 0;
         var _loc2_:int = 0;
         _loc1_ = this.calcUserRank();
         if(_loc1_ > this.userProfile.data.userRank)
         {
            this.output.myrank_mc.play();
            this.userProfile.data.userRank = _loc1_;
            this.tracker.trackPageview("/BTD4/userrank" + _loc1_);
            MyNK.ey.user.setAchievement(180,100 * _loc1_ / 10);
            MyNK.ey.user.setAchievement(183,100 * _loc1_ / 30);
            MyNK.ey.user.setAchievement(185,100 * _loc1_ / 60);
            MyNK.ey.user.data.level = _loc1_;
            this.submitRank();
            _loc2_ = 1;
            while(_loc2_ <= _loc1_)
            {
               this.userProfile.data.towerUnlocks[_loc2_ - 1] = 1;
               _loc2_++;
            }
            this.userProfile.flush();
            if(_loc1_ <= 31)
            {
               this.checkForTowerUnlocks(true);
            }
         }
      }
      
      public function checkForTowerUnlocks(param1:Boolean = false) : *
      {
         var _loc2_:int = 0;
         _loc2_ = -2;
         while(_loc2_ < 31)
         {
            if(this.userProfile.data.towerUnlocks[_loc2_] == 1)
            {
               this.doTowerUnlock(_loc2_,param1);
            }
            _loc2_++;
         }
      }
      
      public function doTowerUnlock(param1:int, param2:Boolean = false) : *
      {
         var _loc3_:String = null;
         _loc3_ = "";
         var _loc4_:int = param1;
         switch(_loc4_)
         {
            case 0:
               §§push(0);
               break;
            case 1:
               §§push(1);
               break;
            case 2:
               §§push(2);
               break;
            case 3:
               §§push(3);
               break;
            case 4:
               §§push(4);
               break;
            case 5:
               §§push(5);
               break;
            case 6:
               §§push(6);
               break;
            case 7:
               §§push(7);
               break;
            case 8:
               §§push(8);
               break;
            case 9:
               §§push(9);
               break;
            case 10:
               §§push(10);
               break;
            case 11:
               §§push(11);
               break;
            case 12:
               §§push(12);
               break;
            default:
               switch(_loc4_)
               {
                  case 13:
                     §§push(13);
                     break;
                  case 14:
                     §§push(14);
                     break;
                  case 15:
                     §§push(15);
                     break;
                  case 16:
                     §§push(16);
                     break;
                  case 17:
                     §§push(17);
                     break;
                  case 18:
                     §§push(18);
                     break;
                  case 19:
                     §§push(19);
                     break;
                  case 20:
                     §§push(20);
                     break;
                  case 21:
                     §§push(21);
                     break;
                  case 22:
                     §§push(22);
                     break;
                  case 23:
                     §§push(23);
                     break;
                  case 24:
                     §§push(24);
                     break;
                  case 25:
                     §§push(25);
                     break;
                  case 26:
                     §§push(26);
                     break;
                  case 27:
                     §§push(27);
                     break;
                  case 28:
                     §§push(28);
                     break;
                  case 29:
                     §§push(29);
                     break;
                  case 30:
                     §§push(30);
                     break;
                  case 32:
                     §§push(31);
                     break;
                  case -1:
                     §§push(32);
                     break;
                  case -2:
                     §§push(33);
                     break;
                  default:
                     §§push(34);
               }
         }
         switch(§§pop())
         {
            case 0:
               _loc3_ = "darttower";
               break;
            case 1:
               _loc3_ = "tacktower";
               break;
            case 2:
               _loc3_ = "boomerang";
               break;
            case 3:
               _loc3_ = "bombtower";
               break;
            case 4:
               _loc3_ = "spikes";
               break;
            case 5:
               _loc3_ = "icetower";
               break;
            case 6:
               _loc3_ = "mortartower";
               break;
            case 7:
               _loc3_ = "pineapple";
               break;
            case 8:
               _loc3_ = "gluetower";
               break;
            case 9:
               _loc3_ = "beacon";
               break;
            case 10:
               _loc3_ = "glue";
               break;
            case 11:
               _loc3_ = "planetower";
               break;
            case 12:
               _loc3_ = "shiptower";
               break;
            case 13:
               _loc3_ = "wizardtower";
               break;
            case 14:
               _loc3_ = "supermonkey";
               break;
            case 15:
               _loc3_ = "moneytower";
               break;
            case 16:
               _loc3_ = "bomb4";
               break;
            case 17:
               _loc3_ = "beacon4";
               break;
            case 18:
               _loc3_ = "dart4";
               break;
            case 19:
               _loc3_ = "boomerang4";
               break;
            case 20:
               _loc3_ = "ship4";
               break;
            case 21:
               _loc3_ = "tack4";
               break;
            case 22:
               _loc3_ = "mortar4";
               break;
            case 23:
               _loc3_ = "ice4";
               break;
            case 24:
               _loc3_ = "gluetower4";
               break;
            case 25:
               _loc3_ = "sandboxmode";
               break;
            case 26:
               _loc3_ = "monkeyace4";
               break;
            case 27:
               _loc3_ = "money4";
               break;
            case 28:
               _loc3_ = "wizard4";
               break;
            case 29:
               _loc3_ = "super4";
               break;
            case 30:
               _loc3_ = "apopalypsemode";
               break;
            case 31:
               _loc3_ = "dartling4";
               break;
            case 32:
               _loc3_ = "dartlingtower";
               break;
            case 33:
               _loc3_ = "spikefactory";
         }
         if(param1 < 16 && Boolean(this.limitTowers[param1 + 2]))
         {
            if(this.darttowerbtn)
            {
               this[_loc3_ + "btn"].addEventListener(MouseEvent.MOUSE_DOWN,this.clickTowerBtn);
               this[_loc3_ + "btn"].addEventListener(MouseEvent.ROLL_OVER,this.rolloverTowerBtn);
               this[_loc3_ + "btn"].addEventListener(MouseEvent.ROLL_OUT,this.rolloffTowerBtn);
               this[_loc3_ + "btn"].gotoAndStop(2);
               this[_loc3_ + "btn"].buttonMode = true;
            }
         }
         if(param2 && (param1 < 31 && param1 != 0))
         {
            this.collectUnlockBox.inner.newrank_txt.text = this.userProfile.data.userRank;
            if(this.NK_Items["maxrank"] == 1)
            {
               this.collectUnlockBox.inner.buymaxrank_btn.visible = false;
            }
            this.collectUnlockBox.inner.gotoAndStop(_loc3_);
            this.collectUnlockBox.gotoAndPlay(2);
            this.rankUpSnd.play();
         }
      }
      
      public function relockTowers() : *
      {
         var _loc1_:String = null;
         var _loc2_:int = 0;
         _loc1_ = "TowerName";
         _loc2_ = -2;
         while(_loc2_ < 16)
         {
            switch(_loc2_)
            {
               case 0:
                  _loc1_ = "darttower";
                  break;
               case 1:
                  _loc1_ = "tacktower";
                  break;
               case 2:
                  _loc1_ = "boomerang";
                  break;
               case 3:
                  _loc1_ = "bombtower";
                  break;
               case 4:
                  _loc1_ = "spikes";
                  break;
               case 5:
                  _loc1_ = "icetower";
                  break;
               case 6:
                  _loc1_ = "mortartower";
                  break;
               case 7:
                  _loc1_ = "pineapple";
                  break;
               case 8:
                  _loc1_ = "gluetower";
                  break;
               case 9:
                  _loc1_ = "beacon";
                  break;
               case 10:
                  _loc1_ = "glue";
                  break;
               case 11:
                  _loc1_ = "planetower";
                  break;
               case 12:
                  _loc1_ = "shiptower";
                  break;
               case 13:
                  _loc1_ = "wizardtower";
                  break;
               case 14:
                  _loc1_ = "supermonkey";
                  break;
               case 15:
                  _loc1_ = "moneytower";
                  break;
               case -1:
                  _loc1_ = "dartlingtower";
                  break;
               case -2:
                  _loc1_ = "spikefactory";
            }
            this[_loc1_ + "btn"].removeEventListener(MouseEvent.MOUSE_DOWN,this.clickTowerBtn);
            this[_loc1_ + "btn"].removeEventListener(MouseEvent.ROLL_OVER,this.rolloverTowerBtn);
            this[_loc1_ + "btn"].removeEventListener(MouseEvent.ROLL_OUT,this.rolloffTowerBtn);
            this[_loc1_ + "btn"].gotoAndStop(1);
            this[_loc1_ + "btn"].buttonMode = false;
            _loc2_++;
         }
      }
      
      public function buildTrack() : Boolean
      {
         var _loc1_:Boolean = false;
         var _loc2_:int = 0;
         var _loc3_:MovieClip = null;
         var _loc4_:* = undefined;
         var _loc5_:Track = null;
         var _loc6_:* = undefined;
         var _loc7_:* = 0;
         var _loc8_:Point = null;
         _loc1_ = false;
         _loc2_ = 0;
         while(_loc2_ < this.playarea.numChildren)
         {
            _loc4_ = this.playarea.getChildAt(_loc2_);
            if(_loc4_ is EntryPoint && !_loc4_.used)
            {
               _loc5_ = new Track();
               this.tracks.push(_loc5_);
               _loc5_.entry = _loc4_;
               _loc4_.used = true;
               _loc1_ = true;
               break;
            }
            _loc2_++;
         }
         if(!_loc1_)
         {
            return false;
         }
         _loc3_ = _loc5_.entry;
         _loc2_ = 0;
         while(_loc2_ < this.playarea.numChildren)
         {
            _loc6_ = this.playarea.getChildAt(_loc2_);
            if(_loc6_ is TrackPiece && !_loc6_.done)
            {
               if(_loc6_.first.hitTestObject(_loc3_))
               {
                  _loc6_.done = true;
                  _loc7_ = 0;
                  while(_loc7_ < _loc6_.nodes.length)
                  {
                     _loc8_ = new Point(_loc6_.nodes[_loc7_].x + _loc6_.x,_loc6_.nodes[_loc7_].y + _loc6_.y);
                     _loc5_.nodes.push(_loc8_);
                     _loc7_++;
                  }
                  _loc3_ = _loc6_.last;
                  _loc2_ = -1;
               }
               else if(_loc6_.last.hitTestObject(_loc3_))
               {
                  _loc6_.done = true;
                  _loc7_ = _loc6_.nodes.length - 1;
                  while(_loc7_ >= 0)
                  {
                     _loc8_ = new Point(_loc6_.nodes[_loc7_].x + _loc6_.x,_loc6_.nodes[_loc7_].y + _loc6_.y);
                     _loc5_.nodes.push(_loc8_);
                     _loc7_--;
                  }
                  _loc3_ = _loc6_.first;
                  _loc2_ = -1;
               }
            }
            _loc2_++;
         }
         return _loc1_;
      }
      
      public function verifyTrack(param1:Track) : *
      {
         var _loc2_:Point = null;
         var _loc3_:int = 0;
         var _loc4_:* = undefined;
         if(param1.nodes.length > 0)
         {
            _loc2_ = new Point(param1.nodes[param1.nodes.length - 1].x,param1.nodes[param1.nodes.length - 1].y);
            _loc3_ = 0;
            while(_loc3_ < this.playarea.numChildren)
            {
               _loc4_ = this.playarea.getChildAt(_loc3_);
               if(_loc4_.name == "Exit" && !_loc4_.used)
               {
                  if(_loc4_.hitTestPoint(_loc2_.x,_loc2_.y))
                  {
                     param1.exit = _loc4_;
                     _loc4_.used = true;
                     param1.verified = true;
                  }
               }
               _loc3_++;
            }
         }
         else
         {
            param1.verified = false;
         }
      }
      
      public function BuildLevels() : *
      {
         var _loc1_:int = 0;
         var _loc2_:int = 0;
         var _loc3_:int = 0;
         var _loc4_:int = 0;
         var _loc5_:int = 0;
         var _loc6_:int = 0;
         if(this.challenge == 4)
         {
            return;
         }
         _loc1_ = 1;
         this.ABSTL(14,1,_loc1_);
         _loc1_ = 2;
         this.ABSTL(30,1,_loc1_);
         _loc1_ = 3;
         this.ABSTL(10,1,_loc1_);
         this.ABSTL(5,2,_loc1_);
         this.ABSTL(10,1,_loc1_);
         _loc1_ = 4;
         this.ABSTL(20,1,_loc1_);
         this.ABSTL(15,2,_loc1_);
         this.ABSTL(10,1,_loc1_);
         _loc1_ = 5;
         this.ABSTL(10,2,_loc1_);
         this.ABSTL(5,1,_loc1_);
         this.ABSTL(10,2,_loc1_);
         _loc1_ = 6;
         this.ABSTL(4,3,_loc1_);
         this.ABSTL(15,1,_loc1_);
         this.ABSTL(15,2,_loc1_);
         _loc1_ = 7;
         this.ABSTL(10,2,_loc1_);
         this.ABSTL(5,3,_loc1_);
         this.ABSTL(20,1,_loc1_);
         this.ABSTL(15,2,_loc1_);
         _loc1_ = 8;
         this.ABSTL(20,2,_loc1_);
         this.ABSTL(2,3,_loc1_);
         this.ABSTL(10,1,_loc1_);
         this.ABSTL(15,3,_loc1_);
         _loc1_ = 9;
         this.ABSTL(10,3,_loc1_);
         this.ABSTL(12,2,_loc1_);
         this.ABSTL(10,1,_loc1_);
         this.ABSTL(5,3,_loc1_);
         _loc1_ = 10;
         this.ABSTL(100,2,_loc1_);
         _loc1_ = 11;
         this.ABSTL(2,4,_loc1_);
         this.ABSTL(12,3,_loc1_);
         this.ABSTL(10,2,_loc1_);
         this.ABSTL(5,1,_loc1_);
         _loc1_ = 12;
         this.ABSTL(10,3,_loc1_);
         this.ABSTL(15,2,_loc1_);
         this.ABSTL(5,4,_loc1_);
         _loc1_ = 13;
         this.ABSTL(20,1,_loc1_);
         this.ABSTL(10,4,_loc1_);
         this.ABSTL(25,3,_loc1_);
         _loc1_ = 14;
         this.ABSTL(5,1,_loc1_);
         this.ABSTL(5,2,_loc1_);
         this.ABSTL(5,3,_loc1_);
         this.ABSTL(5,4,_loc1_);
         this.ABSTL(10,1,_loc1_);
         this.ABSTL(10,2,_loc1_);
         this.ABSTL(10,3,_loc1_);
         this.ABSTL(10,4,_loc1_);
         _loc1_ = 15;
         this.ABSTL(20,1,_loc1_);
         this.ABSTL(3,5,_loc1_);
         this.ABSTL(15,3,_loc1_);
         this.ABSTL(10,4,_loc1_);
         _loc1_ = 16;
         this.ABSTL(20,3,_loc1_);
         this.ABSTL(13,4,_loc1_);
         this.ABSTL(5,5,_loc1_);
         _loc1_ = 17;
         this.ABSTL(15,3,_loc1_);
         this.ABSTL(20,4,_loc1_);
         this.ABSTL(5,5,_loc1_);
         this.ABSTL(8,4,_loc1_);
         _loc1_ = 18;
         this.ABSTL(80,3,_loc1_);
         _loc1_ = 19;
         this.ABSTL(5,3,_loc1_);
         this.ABSTL(5,4,_loc1_);
         this.ABSTL(11,5,_loc1_);
         this.ABSTL(5,4,_loc1_);
         this.ABSTL(3,5,_loc1_);
         _loc1_ = 20;
         this.ABSTL(8,6,_loc1_);
         _loc1_ = 21;
         this.ABSTL(10,5,_loc1_);
         this.ABSTL(6,5,_loc1_);
         _loc1_ = 22;
         this.ABSTL(9,7,_loc1_);
         _loc1_ = 23;
         this.ABSTL(6,6,_loc1_);
         this.ABSTL(5,7,_loc1_);
         _loc1_ = 24;
         this.ABSTL(1,11,_loc1_);
         _loc1_ = 25;
         this.ABSTL(6,9,_loc1_);
         _loc1_ = 26;
         this.ABSTL(5,4,_loc1_);
         this.ABSTL(6,5,_loc1_);
         this.ABSTL(4,6,_loc1_);
         this.ABSTL(4,5,_loc1_);
         this.ABSTL(5,4,_loc1_);
         this.ABSTL(3,7,_loc1_);
         _loc1_ = 27;
         this.ABSTL(100,4,_loc1_);
         _loc1_ = 28;
         this.ABSTL(7,8,_loc1_);
         this.ABSTL(3,9,_loc1_);
         _loc1_ = 29;
         this.ABSTL(70,5,_loc1_);
         _loc1_ = 30;
         this.ABSTL(10,8,_loc1_);
         _loc1_ = 31;
         this.ABSTL(18,9,_loc1_);
         _loc1_ = 32;
         this.ABSTL(25,6,_loc1_);
         this.ABSTL(30,7,_loc1_);
         this.ABSTL(8,8,_loc1_);
         _loc1_ = 33;
         this.ABSTL(50,11,_loc1_);
         _loc1_ = 34;
         this.ABSTL(14,9,_loc1_);
         _loc1_ = 35;
         this.ABSTL(25,7,_loc1_);
         this.ABSTL(5,10,_loc1_);
         this.ABSTL(35,5,_loc1_);
         this.ABSTL(3,10,_loc1_);
         _loc1_ = 36;
         this.ABSTL(90,5,_loc1_);
         _loc1_ = 37;
         this.ABSTL(20,6,_loc1_);
         this.ABSTL(20,7,_loc1_);
         this.ABSTL(15,8,_loc1_);
         this.ABSTL(15,9,_loc1_);
         _loc1_ = 38;
         this.ABSTL(20,7,_loc1_);
         this.ABSTL(20,8,_loc1_);
         this.ABSTL(16,9,_loc1_);
         this.ABSTL(12,10,_loc1_);
         _loc1_ = 39;
         this.ABSTL(10,6,_loc1_);
         this.ABSTL(10,7,_loc1_);
         this.ABSTL(20,8,_loc1_);
         this.ABSTL(20,9,_loc1_);
         this.ABSTL(22,10,_loc1_);
         _loc1_ = 40;
         this.ABSTL(10,10,_loc1_);
         this.ABSTL(20,1,_loc1_);
         this.ABSTL(4,12,_loc1_);
         _loc1_ = 41;
         this.ABSTL(80,6,_loc1_);
         this.ABSTL(80,7,_loc1_);
         _loc1_ = 42;
         this.ABSTL(40,8,_loc1_);
         this.ABSTL(30,10,_loc1_);
         _loc1_ = 43;
         this.ABSTL(10,10,_loc1_);
         this.ABSTL(10,12,_loc1_);
         _loc1_ = 44;
         this.ABSTL(5,12,_loc1_);
         this.ABSTL(40,9,_loc1_);
         this.ABSTL(30,7,_loc1_);
         _loc1_ = 45;
         this.ABSTL(25,10,_loc1_);
         this.ABSTL(200,5,_loc1_);
         this.ABSTL(8,8,_loc1_);
         _loc1_ = 46;
         this.ABSTL(1,13,_loc1_);
         _loc1_ = 47;
         this.ABSTL(20,12,_loc1_);
         this.ABSTL(70,11,_loc1_);
         _loc1_ = 48;
         this.ABSTL(120,11,_loc1_);
         this.ABSTL(50,10,_loc1_);
         _loc1_ = 49;
         this.ABSTL(10,10,_loc1_);
         this.ABSTL(10,11,_loc1_);
         this.ABSTL(18,12,_loc1_);
         this.ABSTL(20,9,_loc1_);
         this.ABSTL(22,10,_loc1_);
         _loc1_ = 50;
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(8,8,_loc1_);
         this.ABSTL(20,1,_loc1_);
         this.ABSTL(20,12,_loc1_);
         this.ABSTL(1,13,_loc1_);
         _loc1_ = 51;
         this.ABSTL(28,12,_loc1_);
         this.ABSTL(10,10,_loc1_);
         _loc1_ = 52;
         this.ABSTL(25,10,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(5,12,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(5,12,_loc1_);
         _loc1_ = 53;
         this.ABSTL(50,11,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(5,1,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(5,1,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(1,1,_loc1_);
         this.ABSTL(1,13,_loc1_);
         _loc1_ = 54;
         this.ABSTL(15,12,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(5,12,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(15,12,_loc1_);
         _loc1_ = 55;
         this.ABSTL(40,10,_loc1_);
         this.ABSTL(12,8,_loc1_);
         this.ABSTL(19,12,_loc1_);
         this.ABSTL(1,13,_loc1_);
         _loc1_ = 56;
         this.ABSTL(120,10,_loc1_);
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(25,12,_loc1_);
         _loc1_ = 57;
         this.ABSTL(2,13,_loc1_);
         this.ABSTL(20,10,_loc1_);
         this.ABSTL(2,13,_loc1_);
         this.ABSTL(20,10,_loc1_);
         this.ABSTL(15,12,_loc1_);
         _loc1_ = 58;
         this.ABSTL(1,13,_loc1_);
         this.ABSTL(25,10,_loc1_);
         this.ABSTL(2,13,_loc1_);
         this.ABSTL(20,12,_loc1_);
         _loc1_ = 59;
         this.ABSTL(50,12,_loc1_);
         _loc1_ = 60;
         this.ABSTL(1,14,_loc1_);
         _loc1_ = 61;
         this.ABSTL(20,12,_loc1_);
         this.ABSTL(20,10,_loc1_);
         this.ABSTL(10,12,_loc1_);
         this.ABSTL(20,10,_loc1_);
         _loc1_ = 62;
         this.ABSTL(2,13,_loc1_);
         this.ABSTL(200,11,_loc1_);
         _loc1_ = 63;
         this.ABSTL(50,10,_loc1_);
         this.ABSTL(37,12,_loc1_);
         this.ABSTL(18,8,_loc1_);
         _loc1_ = 64;
         this.ABSTL(7,13,_loc1_);
         _loc1_ = 65;
         this.ABSTL(100,9,_loc1_);
         this.ABSTL(50,10,_loc1_);
         this.ABSTL(20,12,_loc1_);
         this.ABSTL(2,13,_loc1_);
         _loc1_ = 66;
         this.ABSTL(9,13,_loc1_);
         _loc1_ = 67;
         this.ABSTL(5,13,_loc1_);
         this.ABSTL(14,1,_loc1_);
         this.ABSTL(15,12,_loc1_);
         this.ABSTL(14,1,_loc1_);
         this.ABSTL(5,13,_loc1_);
         _loc1_ = 68;
         this.ABSTL(4,13,_loc1_);
         this.ABSTL(14,1,_loc1_);
         this.ABSTL(1,14,_loc1_);
         _loc1_ = 69;
         this.ABSTL(30,8,_loc1_);
         this.ABSTL(100,12,_loc1_);
         _loc1_ = 70;
         this.ABSTL(200,10,_loc1_);
         this.ABSTL(3,13,_loc1_);
         _loc1_ = 71;
         this.ABSTL(10,13,_loc1_);
         this.ABSTL(30,12,_loc1_);
         _loc1_ = 72;
         this.ABSTL(1,14,_loc1_);
         this.ABSTL(30,1,_loc1_);
         this.ABSTL(1,14,_loc1_);
         _loc1_ = 73;
         this.ABSTL(5,13,_loc1_);
         this.ABSTL(30,1,_loc1_);
         this.ABSTL(1,14,_loc1_);
         this.ABSTL(14,1,_loc1_);
         this.ABSTL(2,13,_loc1_);
         _loc1_ = 74;
         this.ABSTL(100,12,_loc1_);
         this.ABSTL(1,14,_loc1_);
         this.ABSTL(100,12,_loc1_);
         _loc1_ = 75;
         this.ABSTL(1,14,_loc1_);
         this.ABSTL(14,8,_loc1_);
         this.ABSTL(2,13,_loc1_);
         this.ABSTL(1,14,_loc1_);
         this.ABSTL(14,8,_loc1_);
         this.ABSTL(2,13,_loc1_);
         this.ABSTL(14,1,_loc1_);
         this.ABSTL(1,14,_loc1_);
         _loc2_ = 76;
         while(_loc2_ < 250)
         {
            _loc3_ = 7 + _loc2_ - 75;
            _loc4_ = 0;
            while(_loc4_ < _loc3_)
            {
               _loc5_ = 9;
               _loc6_ = Helpers.random(_loc2_);
               if(this.diff == "medium")
               {
                  _loc6_ += 3;
               }
               if(this.diff == "hard")
               {
                  _loc6_ += 7;
               }
               if(_loc6_ > 10)
               {
                  _loc5_ = 10;
               }
               if(_loc6_ > 47)
               {
                  _loc5_ = 12;
               }
               if(_loc6_ > 67)
               {
                  _loc5_ = 13;
               }
               if(_loc6_ > 77)
               {
                  _loc5_ = 14;
               }
               switch(_loc5_)
               {
                  case 5:
                  case 6:
                  case 7:
                  case 8:
                  case 9:
                  case 10:
                  case 11:
                     this.ABSTL(10,_loc5_,_loc2_);
                     break;
                  case 12:
                     this.ABSTL(_loc2_ - 65,_loc5_,_loc2_);
                     break;
                  case 13:
                     this.ABSTL(_loc2_ - 70,_loc5_,_loc2_);
                     break;
                  case 14:
                     this.ABSTL(Math.round((_loc2_ - 75) / 3),_loc5_,_loc2_);
               }
               _loc4_++;
            }
            _loc2_++;
         }
         this.ABSTL(9999,14,250);
      }
      
      public function ABSTL(param1:*, param2:*, param3:*) : *
      {
         var _loc4_:int = 0;
         _loc4_ = 0;
         while(_loc4_ < param1)
         {
            this.ABTL(param3,param2);
            _loc4_++;
         }
      }
      
      public function ABTL(param1:*, param2:*) : *
      {
         var _loc3_:Array = null;
         if(!this.levelsArray[param1 - 1])
         {
            _loc3_ = new Array();
            this.levelsArray[param1 - 1] = _loc3_;
         }
         this.levelsArray[param1 - 1].push(param2);
      }
      
      public function GetNextLevelHint() : *
      {
         if(this.curLevel.value >= this.levelHints.length)
         {
            return "";
         }
         if(this.levelHints[this.curLevel.value])
         {
            return this.levelHints[this.curLevel.value];
         }
         return "";
      }
      
      internal function sndToggle(param1:MouseEvent) : *
      {
         if(this.output.sndbtn.currentFrame == 1)
         {
            this.tracker.trackPageview("/BTD4/muteSound");
            this.userProfile.data.soundMute = true;
         }
         else
         {
            this.userProfile.data.soundMute = false;
         }
         this.output.sndbtn.play();
      }
      
      internal function musToggle(param1:MouseEvent) : *
      {
         if(this.output.sndbtn.currentFrame == 1)
         {
            if(this.output.musbtn.currentFrame == 1)
            {
               this.tracker.trackPageview("/BTD4/muteMusic");
               this.userProfile.data.musicMute = true;
            }
            else
            {
               this.userProfile.data.musicMute = false;
            }
            this.output.musbtn.play();
         }
      }
      
      internal function BuildLevelHints() : *
      {
         this.levelHints[0] = "";
         this.levelHints[1] = "I really should make level 1 harder. Has anyone ever leaked a bloon on level 1?";
         this.levelHints[2] = "Once you have unlocked a tower type, you won\'t ever need to unlock it again.";
         this.levelHints[3] = "Your career progress is saved every time you pass a round.";
         this.levelHints[4] = "RBE means Red Bloon Equivalent and tells you how many bloons you will have to pop in the current round.";
         this.levelHints[5] = "You can save your game at the end of any round. This feature requires a MochiGames account. It\'s fast, easy and free.";
         this.levelHints[6] = "Target priority First means the tower will target whatever bloon has traveled the furthest";
         this.levelHints[7] = "The Pop Count under the tower name is how many bloons that thing has popped.";
         this.levelHints[8] = "Target priority Last means the tower will target whatever bloon has traveled the least distance";
         this.levelHints[9] = "Road spikes are good for getting those bloons that slip through your defenses.";
         this.levelHints[10] = "To recap, yellows spawn greens, that spawn blues, that spawn reds. Yellows move very fast.";
         this.levelHints[11] = "";
         this.levelHints[12] = "Target priority Strong means the tower will target the highest ranked bloon it can reach.";
         this.levelHints[13] = "Target priority Weak means the tower will target the lowest ranked bloon in its attack radius.";
         this.levelHints[14] = "Pink bloons are even bigger than yellows because you guessed it... they contain a yellow.";
         this.levelHints[15] = "The coveted fourth upgrade for each tower type is extremely powerful. Each one needs to be unlocked before use.";
         this.levelHints[16] = "";
         this.levelHints[17] = "80 greens.";
         this.levelHints[18] = "";
         this.levelHints[19] = "";
         this.levelHints[20] = "Where there are multiple paths for bloons, they will choose one at random.";
         this.levelHints[21] = "";
         this.levelHints[22] = "Monkey glue is good on levels with multiple paths - you can split the oncoming streams.";
         this.levelHints[23] = "A Camo bloon is coming next level. Camo bloons cannot be targeted by towers that cannot detect them. Use spikes if you need.";
         this.levelHints[24] = "Zebra bloons contain 1 black and 1 white bloon - and they are immune to bombs and ice!";
         this.levelHints[25] = "";
         this.levelHints[26] = "You cannot place normal towers onto water. You have to use something that floats...";
         this.levelHints[27] = "Lead bloons move slowly but are immune to anything sharp. You need something firey or explosive to crack them open.";
         this.levelHints[28] = "In BTD4, every tower type has 4 sequential upgrades. The fourth upgrade is extra powerful.";
         this.levelHints[29] = "Black bloons are immune to bombs, white ones are immune to freezing.";
         this.levelHints[30] = "Did you know the bomb tower missile upgrade also gives a slight fire rate increase?";
         this.levelHints[31] = "";
         this.levelHints[32] = "Lead bloons are too heavy to be affected by Tornado magic!";
         this.levelHints[33] = "";
         this.levelHints[34] = "At the end of the next round are 3 rainbow bloons. They contain 2 Zebra bloons, enjoy.";
         this.levelHints[35] = "";
         this.levelHints[36] = "";
         this.levelHints[37] = "Monkey Aces are best suited to more spread out tracks where they can inflict the most poppage.";
         this.levelHints[38] = "";
         this.levelHints[39] = "Ceramic bloons take several shots to destroy - then when you do you are greeted by 2 rainbows. Also glue cannot slow them down!";
         this.levelHints[40] = "Monkey Buccaneer is a powerful mid-level tower for a good price. However they can only be placed in water.";
         this.levelHints[41] = "";
         this.levelHints[42] = "";
         this.levelHints[43] = "Browns, leads, whites. Don\'t you hate pesky lead bloons?";
         this.levelHints[44] = "";
         this.levelHints[45] = "";
         this.levelHints[46] = "Did you enjoy your old friend the M.O.A.B? You didn\'t think we\'d gotten rid of it did you?";
         this.levelHints[47] = "Wizard\'s whirlwind and tempest tornado spells will thaw bloons and blow the glue off - so position these carefully!";
         this.levelHints[48] = "Spend your money wisely, you get less after round 50 and even less again after 60.";
         this.levelHints[49] = "Level 50 coming up, good luck.";
         this.levelHints[50] = "";
         this.levelHints[51] = "Sometimes more towers with less upgrades are better, sometimes less towers with more upgrades are better, it\'s up to you to decide.";
         this.levelHints[52] = "";
         this.levelHints[53] = "Banana Farms can be a good long term investment. The earlier in the game you buy them the better their payoff will be.";
         this.levelHints[54] = "";
         this.levelHints[55] = "Every time a baby laughs or a lamb frollicks, a rainbow appears. In this case, 120 will appear.";
         this.levelHints[56] = "BTD Science 101 - of all towers in the game, only the mortar with bloon buster upgrade can strip more than 1 layer of bloon at a time.";
         this.levelHints[57] = "";
         this.levelHints[58] = "If you manage to beat level " + this.max_level + ", you can opt to play on in \'free play\' mode until you run out of lives.";
         this.levelHints[59] = "The B.F.B. The biggest and most feared bloon of all. All I can say is you had better be ready...";
         this.levelHints[60] = "";
         this.levelHints[61] = "";
         this.levelHints[62] = "You cannot save your game once you start playing free play mode.";
         this.levelHints[63] = "";
         this.levelHints[64] = "Eight. Count them.";
         this.levelHints[65] = "";
         this.levelHints[66] = "B.F.B stands for Brutal Floating Behemoth. What you were thinking?";
         this.levelHints[67] = "";
         this.levelHints[68] = "100 brown bloons heading down. If you have your defenses well placed this should give you some decent cash. If not, sorry.";
         this.levelHints[69] = "";
         this.levelHints[70] = "You might think that the game is lagging a bit by now, but it\'s really your mind speeding up. Think of it like bullet-time in The Matrix.";
         this.levelHints[71] = "";
         this.levelHints[72] = "";
         this.levelHints[73] = "";
         this.levelHints[74] = "This is the true final level. You know it\'s going to be all B.F.Bs and M.O.A.Bs right?";
      }
      
      public function getTotalRBE(param1:int) : *
      {
         var _loc2_:int = 0;
         var _loc3_:int = 0;
         _loc2_ = 0;
         _loc3_ = 0;
         while(_loc3_ < this.levelsArray[param1 - 1].length)
         {
            _loc2_ += this.calcRBE(this.levelsArray[param1 - 1][_loc3_]);
            _loc3_++;
         }
         return _loc2_;
      }
      
      public function calcRBE(param1:int) : *
      {
         var _loc2_:int = param1;
         switch(_loc2_)
         {
            case 1:
               §§push(0);
               break;
            case 2:
               §§push(1);
               break;
            case 3:
               §§push(2);
               break;
            case 4:
               §§push(3);
               break;
            case 5:
               §§push(4);
               break;
            case 6:
               §§push(5);
               break;
            case 7:
               §§push(6);
               break;
            case 8:
               §§push(7);
               break;
            case 9:
               §§push(8);
               break;
            case 10:
               §§push(9);
               break;
            case 11:
               §§push(10);
               break;
            case 12:
               §§push(11);
               break;
            case 13:
               §§push(12);
               break;
            default:
               if(14 === _loc2_)
               {
                  §§push(13);
                  break;
               }
               §§push(14);
         }
         switch(§§pop())
         {
            case 0:
               return 1;
            case 1:
               return 2;
            case 2:
               return 3;
            case 3:
               return 4;
            case 4:
               return 5;
            case 5:
               return 11;
            case 6:
               return 11;
            case 7:
               return 23;
            case 8:
               return 23;
            case 9:
               return 47;
            case 10:
               return 9;
            case 11:
               return 103;
            case 12:
               return 613;
            case 13:
               return 2884;
            default:
               return;
         }
      }
      
      internal function frame1() : *
      {
         this.myMenu = new ContextMenu();
         this.myMenu.hideBuiltInItems();
         this.contextMenu = this.myMenu;
         this.ourgame = new ContextMenuItem("Bloons Tower Defense 4 by Ninjakiwi");
         this.copyrightNotice = new ContextMenuItem("© 2009 Kaiparasoft Ltd");
         this.myMenu.customItems.push(this.ourgame,this.copyrightNotice);
      }
      
      internal function frame2() : *
      {
         this.bigbadrect.addEventListener(MouseEvent.CLICK,this.hideRect);
         this.showRectBtn.addEventListener(MouseEvent.CLICK,this.showRect);
         this.mainmenu.visible = false;
         this.chooseDiffBox.visible = false;
         this.sandboxui.visible = false;
         this.storeBtn.visible = false;
         this.errorbox.visible = false;
         this.greyout.visible = false;
         this.alertbox.visible = false;
      }
      
      internal function frame4() : *
      {
         this.prog = this.loaderInfo.bytesLoaded / this.loaderInfo.bytesTotal;
         this.loadbar.scaleX = this.prog;
         stage.frameRate = 35;
      }
      
      internal function frame5() : *
      {
         if(framesLoaded == totalFrames)
         {
            play();
         }
         else
         {
            gotoAndPlay("load");
         }
      }
      
      internal function frame6() : *
      {
         if(Capabilities.playerType == "External")
         {
         }
      }
      
      internal function frame7() : *
      {
         this.introclip.addEventListener(MouseEvent.CLICK,this.gotoNK);
      }
      
      internal function frame10() : *
      {
         if(!this.introclip.done)
         {
            gotoAndPlay("intro");
         }
         else
         {
            MyNK.ey.uiHelper.gameIsReady();
            this.tracker.trackPageview("/BTD4/mainmenu");
         }
      }
      
      internal function frame11() : *
      {
         this.chooseDiffBox.visible = false;
         this.towerinfo.visible = false;
         this.toweroptions.visible = false;
         this.output.roundnum_txt.text = 1;
         this.output.diff_txt.text = "EASY";
         this.roundinfo_mc.money_txt.text = 0;
         this.roundinfo_mc.lives_txt.text = 100;
         this.output.cancelbuybtn.visible = false;
         this.mainmenu.visible = true;
         this.chooseDiffBox.visible = true;
         this.createAccountBox.visible = false;
         this.output.xpbar.visible = false;
         this.trackPreviewmc.visible = false;
      }
      
      internal function frame12() : *
      {
         this.startrnd_btn.visible = false;
         this.towerinfo.visible = false;
         this.mainmenu.premiumtab.doButtonUnlocks();
         this.checkSoundPrefs();
         this.startMusic();
         stop();
      }
   }
}

