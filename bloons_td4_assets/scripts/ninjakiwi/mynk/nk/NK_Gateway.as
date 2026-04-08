package ninjakiwi.mynk.nk
{
   import flash.display.DisplayObjectContainer;
   import flash.events.EventDispatcher;
   import ninjakiwi.mynk.*;
   
   public class NK_Gateway extends EventDispatcher implements IGateway
   {
      
      private var _nkBar:LoginSystem;
      
      private var _nkGameID:String;
      
      private var _debug:Boolean;
      
      private var _user:IGatewayUser;
      
      private var _store:IStore;
      
      private var _uiHelper:IUIHelper;
      
      private var _indicator:LoginStateIndicator;
      
      public function NK_Gateway(param1:String, param2:Boolean = false)
      {
         super();
         this._nkGameID = param1;
         this._debug = param2;
         this._nkBar = new NK_LoginSystem(param1,param2);
         this._user = new NK_GatewayUser(this._nkBar);
         this._store = new NK_Store(this._nkBar);
         this._uiHelper = new NK_UIHelper(this);
         this._indicator = new LoginStateIndicator();
         this._indicator.watchState(this._nkBar.state);
         this._nkBar.displayObject.addChildAt(this._indicator,0);
      }
      
      public function activate() : void
      {
         this._nkBar.load();
      }
      
      public function isConnected() : Boolean
      {
         return this._nkBar.isConnected();
      }
      
      public function get displayObject() : DisplayObjectContainer
      {
         return this._nkBar.displayObject;
      }
      
      public function get state() : LoginState
      {
         return this._nkBar.state;
      }
      
      public function get user() : IGatewayUser
      {
         return this._user;
      }
      
      public function get store() : IStore
      {
         return this._store;
      }
      
      public function get uiHelper() : IUIHelper
      {
         return this._uiHelper;
      }
      
      public function getServerTime() : void
      {
         this._nkBar.remote.call("getServerTime");
      }
      
      public function getAPIVersion() : String
      {
         var result:String = null;
         try
         {
            result = this._nkBar.remote.call("getVersion");
         }
         catch(err:Error)
         {
            §§push(err);
            var _temp_1:* = err;
            err = §§pop();
            result = "unknown";
         }
         return result;
      }
      
      override public function addEventListener(param1:String, param2:Function, param3:Boolean = false, param4:int = 0, param5:Boolean = false) : void
      {
         this._nkBar.displayObject.addEventListener(param1,param2,param3,param4,param5);
         this._user.saveBoss.addEventListener(param1,param2,param3,param4,param5);
         super.addEventListener(param1,param2,param3,param4,param5);
      }
      
      override public function removeEventListener(param1:String, param2:Function, param3:Boolean = false) : void
      {
         super.removeEventListener(param1,param2,param3);
         this.user.saveBoss.removeEventListener(param1,param2,param3);
         this._nkBar.displayObject.removeEventListener(param1,param2,param3);
      }
   }
}

