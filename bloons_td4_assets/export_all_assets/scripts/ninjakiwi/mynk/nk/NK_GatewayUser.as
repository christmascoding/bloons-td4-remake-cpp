package ninjakiwi.mynk.nk
{
   import flash.events.Event;
   import ninjakiwi.mynk.*;
   
   public class NK_GatewayUser implements IGatewayUser
   {
      
      private var _login:LoginSystem;
      
      private var _saveBoss:SaveBoss;
      
      private var _inGameCurrency:int;
      
      public function NK_GatewayUser(param1:LoginSystem)
      {
         super();
         this._login = param1;
         this._saveBoss = new SaveBoss(param1);
         this._login.remote.addEventListener(Msg.CURR_BALANCE_UPDATE,this.inGameCurrencyBalanceHandler);
      }
      
      public function get name() : String
      {
         var _loc1_:String = this._login.remote.call("getUserName");
         if(_loc1_ == "")
         {
            return null;
         }
         return _loc1_;
      }
      
      public function get id() : String
      {
         var _loc1_:String = this._login.remote.call("getUserID");
         if(_loc1_ == "")
         {
            return null;
         }
         return _loc1_;
      }
      
      public function isLoggedIn() : Boolean
      {
         return this._login.state.isCurrently(this._login.state.LOGGED_IN);
      }
      
      public function enforceLogin() : void
      {
         this._login.remote.call("enforcedLogin");
      }
      
      public function get data() : UserData
      {
         return this._saveBoss.data;
      }
      
      public function set data(param1:UserData) : void
      {
         this._saveBoss.data = param1;
      }
      
      public function saveData(param1:Boolean) : void
      {
         this._saveBoss.saveData(param1);
      }
      
      public function get dataWasChanged() : Boolean
      {
         return this._saveBoss.dataWasChanged;
      }
      
      public function get saveBoss() : SaveBoss
      {
         return this._saveBoss;
      }
      
      public function track(param1:String, param2:String, param3:Number, param4:String, param5:String) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("track",param1,param2,param3,param4,param5);
         }
      }
      
      public function forceTrack(param1:String, param2:String, param3:Number, param4:String, param5:String) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("forceTrack",param1,param2,param3,param4,param5);
         }
      }
      
      public function showLeaderboard(param1:*) : void
      {
         this._login.remote.call("showLeaderboard",param1);
      }
      
      public function saveScore(param1:Number, param2:Function, param3:Boolean, param4:int) : void
      {
         if(isNaN(param1))
         {
            param1 = 0;
         }
         if(this.isLoggedIn())
         {
            this._login.remote.call("setScore",param1,param2,param3,param4);
         }
      }
      
      public function showAchievements() : void
      {
         this._login.remote.call("showAchievements");
      }
      
      public function setAchievement(param1:int, param2:int) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("setAchievement",param1,param2);
         }
      }
      
      public function addAwesome(param1:int) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("addAwesome",param1);
         }
      }
      
      public function checkReward(param1:String) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("checkReward",param1);
         }
      }
      
      public function claimReward(param1:String) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("claimReward",param1);
         }
      }
      
      public function redeemCode(param1:String) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("redeemCode",param1);
         }
      }
      
      public function getConsecutiveLoginDaysCount() : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("getConsecutiveLoginDaysCount");
         }
      }
      
      public function get currencyBalance() : int
      {
         return this._inGameCurrency;
      }
      
      public function updateCurrencyBalance() : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("getCurrencyBalance");
         }
      }
      
      public function buyCurrencyItems(param1:Array) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("buyCurrencyItems",param1);
         }
      }
      
      public function getCurrency(param1:int, param2:int, param3:String) : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("getCurrency",param1,param2,param3);
         }
      }
      
      public function getCurrencyInventory() : void
      {
         if(this.isLoggedIn())
         {
            this._login.remote.call("getPremiumCurrencyInventoryForGame");
         }
      }
      
      private function inGameCurrencyBalanceHandler(param1:Event) : void
      {
         this._inGameCurrency = int(param1["payload"]);
      }
   }
}

