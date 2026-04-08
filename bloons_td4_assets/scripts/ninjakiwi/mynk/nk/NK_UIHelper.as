package ninjakiwi.mynk.nk
{
   import flash.events.*;
   import flash.net.*;
   import ninjakiwi.mynk.*;
   
   public class NK_UIHelper extends UIHelper_Base implements IUIHelper
   {
      
      private var _gateway:IGateway;
      
      private var _isInGame:Boolean = false;
      
      private var _gameIsReady:Boolean = true;
      
      private var _eventCue:Array = [];
      
      public function NK_UIHelper(param1:IGateway)
      {
         super();
         this._gateway = param1;
         this._gateway.user.saveBoss.addEventListener(Msg.DATA_READY,this.dataReadyHandler);
      }
      
      public function waitForGame() : void
      {
         this._gameIsReady = false;
      }
      
      public function gameIsReady() : void
      {
         this._gameIsReady = true;
         this.processEventCue();
      }
      
      public function playAsGuest(param1:Event = null) : void
      {
         this._isInGame = true;
         this.postEvent(new Event(SHOW_MAIN_MENU));
      }
      
      public function openLoginPage(param1:Event = null) : void
      {
         navigateToURL(new URLRequest("https://ninjakiwi.com/login"),"_blank");
      }
      
      private function dataReadyHandler(param1:Event) : void
      {
         if(this._gateway.user.isLoggedIn())
         {
            if(!this._isInGame || Boolean(this._gateway.user.saveBoss.dataWasChanged))
            {
               this._isInGame = true;
               this.postEvent(new Event(SHOW_MAIN_MENU));
            }
         }
         else
         {
            this._isInGame = false;
            this.postEvent(new Event(SHOW_LOGIN_OPTIONS));
         }
      }
      
      private function postEvent(param1:Event) : void
      {
         if(!this._gameIsReady)
         {
            this._eventCue.push(param1);
         }
         else
         {
            this.dispatchEvent(param1);
         }
      }
      
      private function processEventCue() : void
      {
         var _loc1_:Event = null;
         for each(_loc1_ in this._eventCue)
         {
            this.dispatchEvent(_loc1_);
         }
         this._eventCue.length = 0;
      }
   }
}

