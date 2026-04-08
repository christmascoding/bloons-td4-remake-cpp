package bloonstd4_fla
{
   import flash.accessibility.*;
   import flash.display.*;
   import flash.errors.*;
   import flash.events.*;
   import flash.external.*;
   import flash.filters.*;
   import flash.geom.*;
   import flash.media.*;
   import flash.net.*;
   import flash.system.*;
   import flash.text.*;
   import flash.text.ime.*;
   import flash.ui.*;
   import flash.utils.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2365")]
   public dynamic class spinnyintro_605 extends MovieClip
   {
      
      public var trackEditorBtn:SimpleButton;
      
      public var iphone_btn:MovieClip;
      
      public var newgamebtn:SimpleButton;
      
      public var mortar_mc:MovieClip;
      
      public var expansionbtn:SimpleButton;
      
      public var kaipbtn:SimpleButton;
      
      public var leaderboardbtn:SimpleButton;
      
      public var skipintro:SimpleButton;
      
      public var clearcookie:SimpleButton;
      
      public var resumegamebtn:SimpleButton;
      
      public var moregames:SimpleButton;
      
      public function spinnyintro_605()
      {
         super();
         addFrameScript(0,this.frame1,58,this.frame59,146,this.frame147,226,this.frame227,402,this.frame403);
      }
      
      public function skipIntroClick(param1:Event) : *
      {
         gotoAndStop("end");
      }
      
      public function clickedExpansion(param1:Event) : *
      {
         var _loc2_:String = "http://www.ninjakiwi.com/Games/Tower-Defense/Bloons-Tower-Defense-4-Expansion.html";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      public function clickHS(param1:Event) : *
      {
         parent.showHS();
      }
      
      public function updateBits() : *
      {
         this.newgamebtn.addEventListener(MouseEvent.CLICK,this.clickedNewGame);
         this.moregames.addEventListener(MouseEvent.CLICK,this.clickedMoreGames);
         this.resumegamebtn.addEventListener(MouseEvent.CLICK,this.loadSaveClick);
         this.trackEditorBtn.addEventListener(MouseEvent.CLICK,this.doEditorClick);
         this.clearcookie.addEventListener(MouseEvent.CLICK,this.clearCookie);
         var _loc1_:* = false;
         if(Boolean(parent.savedGameObj) && Boolean(parent.NKLoggedIn))
         {
            if(parent.savedGameObj.curLevel)
            {
               this.resumegamebtn.alpha = 1;
               this.resumegamebtn.enabled = true;
            }
            else
            {
               _loc1_ = true;
            }
         }
         else
         {
            _loc1_ = true;
         }
         if(_loc1_)
         {
            this.resumegamebtn.removeEventListener(MouseEvent.CLICK,this.loadSaveClick);
            this.resumegamebtn.alpha = 0.5;
            this.resumegamebtn.enabled = false;
         }
      }
      
      public function clickedMoreGames(param1:Event) : *
      {
         var _loc2_:String = "http://ninjakiwi.com/Games/Tower-Defense/Play/Bloons-Tower-Defense-5.html";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      public function clickedNewGame(param1:Event) : *
      {
         visible = false;
         parent.mainmenu.gotoNorm(null);
      }
      
      public function loadSaveClick(param1:Event) : *
      {
         parent.loadSavedGame();
      }
      
      public function doEditorClick(param1:Event) : *
      {
         parent.tracker.trackPageview("/BTD4/editor_goto");
         var _loc2_:String = "http://www.ninjakiwi.com/Games/Level-Editors/Bloons-Tower-Defense-4.html";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      public function clearCookie(param1:Event) : *
      {
         parent.userProfile.clear();
      }
      
      internal function frame1() : *
      {
         this.skipintro.addEventListener(MouseEvent.CLICK,this.skipIntroClick);
      }
      
      internal function frame59() : *
      {
         this.mortar_mc.gotoAndPlay(2);
      }
      
      internal function frame147() : *
      {
         this.mortar_mc.gotoAndPlay(2);
      }
      
      internal function frame227() : *
      {
         this.mortar_mc.gotoAndPlay(2);
      }
      
      internal function frame403() : *
      {
         stop();
         this.leaderboardbtn.addEventListener(MouseEvent.CLICK,this.clickHS);
         this.kaipbtn.addEventListener(MouseEvent.CLICK,this.clickedMoreGames);
         this.expansionbtn.addEventListener(MouseEvent.CLICK,this.clickedExpansion);
         this.updateBits();
      }
   }
}

