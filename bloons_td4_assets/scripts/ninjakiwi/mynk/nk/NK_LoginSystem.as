package ninjakiwi.mynk.nk
{
   import flash.display.*;
   import flash.events.Event;
   import ninjakiwi.mynk.*;
   
   public class NK_LoginSystem extends LoginSystem
   {
      
      private static const URL_LIVE:String = "https://assets.nkstatic.com/nklogin/Banana.swf";
      
      private static const URL_DEBUG:String = "http://kaiparasoft.co.nz/bananaTest/Banana.swf";
      
      private var _debug:Boolean;
      
      public function NK_LoginSystem(param1:String, param2:Boolean = false)
      {
         var _loc3_:String = null;
         this._debug = param2;
         if(this._debug)
         {
            _loc3_ = URL_DEBUG;
         }
         else
         {
            _loc3_ = URL_LIVE;
         }
         super(new RemoteAPIParams(_loc3_,{"gamename":param1},new MovieClip()),"NK Login");
      }
      
      override protected function addAPIListeners() : void
      {
         super.addAPIListeners();
         _remoteAPI.addEventListener(Msg.CONNECT_ERROR,this.connectErrorMsgHandler);
         _remoteAPI.addEventListener(Msg.CONNECTED,this.connectedMsgHandler);
         _remoteAPI.addEventListener(Msg.LOGGED_IN,this.loggedInMsgHandler);
         _remoteAPI.addEventListener(Msg.LOGGED_OUT,this.loggedOutMsgHandler);
      }
      
      private function connectErrorMsgHandler(param1:Event) : void
      {
         _state.receive(Msg.CONNECT_ERROR);
      }
      
      private function connectedMsgHandler(param1:Event) : void
      {
         _state.receive(Msg.CONNECTED);
      }
      
      private function loggedInMsgHandler(param1:Event) : void
      {
         _state.receive(Msg.LOGGED_IN);
      }
      
      private function loggedOutMsgHandler(param1:Event) : void
      {
         _state.receive(Msg.LOGGED_OUT);
      }
   }
}

